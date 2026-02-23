#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <pthread.h>

#include "connhandling.h"

#define HOST_ADDR "0.0.0.0"
#define HOST_PORT 8080

#define RECV_MSG_LEN 1 << 16

#define EXIT_SHUTDOWN 1 << 1

// Declare rust function to be called.
int32_t call_from_c(const char *buf, uint32_t buflen);

int main()
{
    const int sockfd = create_listening_socket(HOST_ADDR, HOST_PORT, 1);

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

    // TODO (GM): Fill buf dynamically!
    char* answer = "HTTP/1.1 200 OK\n\n<h1>Hello motherfucker!</h1>";
    strcpy(buf, answer);
    send(acceptfd, buf, strlen(answer), 0);

    // Close server first, then kill all clients
    printf("Initializing shutdown...\n");
    int shutdown_code = EXIT_SUCCESS;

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
