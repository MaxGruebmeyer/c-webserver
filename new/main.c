#include <stdlib.h>
#include <stdio.h>

#include <unistd.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <poll.h>
#include <pthread.h>

#define HOST_ADDR "0.0.0.0"
#define HOST_PORT 8080

#define EXIT_FAILURE 1
#define MAX_EPOLL_EVENTS 10

int create_listening_socket()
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

int main()
{
    const int sockfd = create_listening_socket();

    struct sockaddr peer_addr;
    socklen_t peer_addrlen = sizeof(peer_addr);
    int acceptfd = accept(sockfd, &peer_addr, &peer_addrlen);
    if (acceptfd == -1) {
        perror("Socket accept() call unsuccessful!");
        exit(EXIT_FAILURE);
    }

    printf("Accepted incoming connection!\n");

    struct pollfd accept_pollfd = {
        .fd = acceptfd,
        .events = POLLIN | POLLRDNORM | POLLRDBAND | POLLPRI | POLLERR | POLLHUP,
    };
    struct pollfd poll_fds[] = { accept_pollfd };

    printf("Calling poll!\n");
    int polled_fd = poll(poll_fds, sizeof(poll_fds) / sizeof(typeof(poll_fds[0])), -1);
    if (polled_fd == -1) {
        perror("poll call failed!");
        exit(EXIT_FAILURE);
    }

    printf("Poll event received!\n");

    // TODO (GM): Recv information here!

    // TODO (GM): Fix Epoll stuff!
    // struct epoll_event epoll_events[MAX_EPOLL_EVENTS];
    // struct epoll_event epoll_ev = {
    //     .events = EPOLLIN,
    //     .data.fd = acceptfd,
    // };
    // int epollfd = epoll_create1(0);

    // if (epollfd == -1) {
    //     perror("epoll_create1 failed!");
    //     exit(EXIT_FAILURE);
    // }

    // if (epoll_ctl(epollfd, EPOLL_CTL_ADD, acceptfd, &epoll_ev) == -1) {
    //     perror("epoll_ctl: acceptfd failed!");
    //     exit(EXIT_FAILURE);
    // }

    // while(1) {
    //     // Wait indefinitly
    //     int nfds = epoll_wait(epollfd, epoll_events, MAX_EPOLL_EVENTS, -1);
    //     if (nfds == -1) {
    //         perror("epoll_wait failed!");
    //         exit(EXIT_FAILURE);
    //     }

    //     printf("Epoll event received!\n");
    //     for (int i = 0; i < nfds; ++i) {
    //         if (epoll_events[i].data.fd != acceptfd) {
    //             continue;
    //         }




    //     }
    // }

    return 0;
}
