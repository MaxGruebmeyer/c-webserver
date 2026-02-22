#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "connhandling.h"

int create_listening_socket(const char* host_addr, const int host_port,
        const int force_addruse)
{
    // Address and connection options
    const int max_connections = 1;
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(host_port),
    };
    inet_aton(host_addr, &addr.sin_addr);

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
    int retval = EXIT_SUCCESS;

    // Shutdown and close all active connections here
    if (shutdown(sockfd, SHUT_WR) == -1) {
        perror("Shutting down accept socket failed!");
        retval |= EXIT_FAILURE;
    }

    int data_len;
    char buf[2048];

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
