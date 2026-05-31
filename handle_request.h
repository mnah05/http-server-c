#ifndef HANDLE_REQUEST_H
#define HANDLE_REQUEST_H

#include <sys/socket.h>
#include <netinet/in.h>

void handle_request(int client_fd, struct sockaddr_in client_addr, socklen_t client_len);

#endif
