#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/wait.h>
#include "handle_request.h"
#define PORT 8080
#define BUFFER_SIZE 8192

void sigchld_handler(int sig)
{
  (void)sig;
  while (waitpid(-1, NULL, WNOHANG) > 0)
    ;
}

int main(void)
{
  // get address related
  int sockfd = socket(AF_INET, SOCK_STREAM, 0); // asking OS to get me fd from OS

  // Allow quick restart (avoid "Address already in use" error)
  int opt = 1;
  setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  // Fill in the address structure
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;         // IPv4
  addr.sin_port = htons(PORT);       // Port 8080 (network byte order)
  addr.sin_addr.s_addr = INADDR_ANY; // accept any address

  // Bind socket to that address
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
  {
    perror("bind");
    return 1;
  }

  int backlog_conn = 5; // number of queued up connections
  // gonna listen to incoming requests
  if (listen(sockfd, backlog_conn) == -1)
  {
    perror("listen");
    return 1;
  }
  // Handle zombie processes from fork()
  signal(SIGCHLD, sigchld_handler);
  printf("Server running on http://localhost:%d\n", PORT);
  printf("Try these commands:\n");
  printf("  curl http://localhost:%d/\n", PORT);
  printf("  curl http://localhost:%d/json\n", PORT);
  printf("  curl -X POST -d \"name=John&age=25\" http://localhost:%d/submit\n\n", PORT);

  while (1)
  {
    // getting client info
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    int client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == 1)
      continue;

    if (fork() == 0)
    {
      close(sockfd); // Child doesn't need listener
      handle_request(client_fd, client_addr, client_len);
      close(client_fd);
      exit(0);
    }
    close(client_fd); // Parent doesn't need client socket
  }
  close(sockfd);
  return 0;
}
