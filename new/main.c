#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#include <unistd.h>
#include <sys/socket.h>

#include <pthread.h>

int main()
{

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation unsuccessful!");
        exit(1);
    }

    // TODO (GM): Change this!
    const int max_connections = 1;
    if (listen(sockfd, max_connections) == -1) {
        perror("Socket listen() call unsuccessful!");
        exit(1);
    }

    int acceptfd = accept(sockfd, );
    if (acceptfd == -1) {
        perror("Socket accept() call unsuccessful!");
        exit(1);
    }


    return 0;
}
