#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <pthread.h>

#define HOST_ADDR "0.0.0.0"
#define HOST_PORT 8080

#define RECV_MSG_LEN 2048

#define EXIT_OK 0
#define EXIT_FAILURE 1
#define EXIT_SHUTDOWN 1 << 1

// Declare rust function to be called.
int32_t call_from_c(const char *buf, uint32_t buflen);

int create_listening_socket(const int force_addruse)
{
    // Address and connection options
    const int max_connections = 1;
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(HOST_PORT),
    };
    inet_aton(HOST_ADDR, &addr.sin_addr);

    // Socket call
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation unsuccessful!");
        exit(EXIT_FAILURE);
    }

    if (force_addruse) {
        printf("Forcing SO_REUSEADDR.\n");
        const int reuse_addr = 1;

        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1) {
            perror("Setting socket option SO_REUSEADDR failed!");
            exit(EXIT_FAILURE);
        }
    }

    // Bind call
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("Socket binding unsuccessful!");
        exit(EXIT_FAILURE);
    }

    // Listen call
    if (listen(sockfd, max_connections) == -1) {
        perror("Socket listen() call unsuccessful!");
        exit(EXIT_FAILURE);
    }

    printf("Now listening on socket %i with addr %s:%i!\n", sockfd, inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
    return sockfd;
}

int graceful_shutdown(const int sockfd) {
    int retval = EXIT_OK;

    // Shutdown and close all active connections here
    if (shutdown(sockfd, SHUT_WR) == -1) {
        perror("Shutting down accept socket failed!");
        retval |= EXIT_FAILURE;
    }

    int data_len;
    char buf[RECV_MSG_LEN];

    while (1) {
        data_len = recv(sockfd, buf, sizeof(buf), 0);
        if (data_len > 0 || errno == EINTR) {
            printf("Still reading after shutdown!\n");
            continue;
        }

        if (data_len == 0) {
            break;
        }

        perror("Error during recv after shutdown!");
        retval |= EXIT_FAILURE;
        break;
    }

    if (close(sockfd) == -1) {
        perror("Closing accept socket failed!");
        retval |= EXIT_FAILURE;
    }

    return retval;
}

int main()
{
    const int sockfd = create_listening_socket(1);

    struct sockaddr peer_addr;
    socklen_t peer_addrlen = sizeof(peer_addr);
    int acceptfd = accept(sockfd, &peer_addr, &peer_addrlen);
    if (acceptfd == -1) {
        perror("Socket accept() call unsuccessful!");
        exit(EXIT_FAILURE);
    }

    printf("Accepted incoming connection!\n");

    char buf[RECV_MSG_LEN];
    ssize_t data_len = recv(acceptfd, buf, sizeof(buf) - 1, 0);
    if (data_len == -1) {
        perror("recv error!");
        exit(EXIT_FAILURE);
    } else if (data_len == 0) {
        printf("Other party has initiated shutdown!\n");
        exit(EXIT_SHUTDOWN);
    }

    buf[data_len] = '\0';
    const int rust_code = call_from_c(buf, data_len);

    printf("Rust returned exit code %i!\n", rust_code);

    // Close server first, then kill all clients
    printf("Initializing shutdown...\n");
    int shutdown_code = EXIT_OK;

    // Shutdown is not needed because it is not in a TCP state
    if (close(sockfd) == -1) {
        perror("Shutting down server socket failed!");
        shutdown_code |= EXIT_FAILURE;
    }

    printf("Stopped accepting new connections.\n");

    shutdown_code |= graceful_shutdown(acceptfd);

    printf("Killed all open client connections.\n");
    return shutdown_code;
}
