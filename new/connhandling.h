#ifndef CONNHANDLING_HEADERS

#define CONNHANDLING_HEADERS

// Creates a new listening socket by calling socket, bind, and listen.
// If force_addruse is set to true the SO_REUSEADDR option will be set.
int create_listening_socket(const char* host_addr, const int host_port,
        const int force_addruse);

// Shuts down the provided socket gracefully by calling shutdown,
//  waiting until all bytes have been received and then closing it.
int graceful_shutdown(const int sockfd);

#endif
