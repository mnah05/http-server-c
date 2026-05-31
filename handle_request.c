#include "handle_request.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 8192

void send_response(int client_fd, int status, const char *status_text, const char *content_type, const char *body)
{
    char response[BUFFER_SIZE];
    int body_len = body ? strlen(body) : 0;
    snprintf(response, sizeof(response),
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %d\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, status_text, content_type, body_len, body ? body : "");

    write(client_fd, response, strlen(response));
}
void handle_request(int client_fd, struct sockaddr_in client_addr, socklen_t client_len)
{
    (void)client_addr;
    (void)client_len;

    char buffer[BUFFER_SIZE] = {0};
    int bytes = read(client_fd, buffer, BUFFER_SIZE - 1);

    if (bytes <= 0)
    {
        close(client_fd);
        return;
    }
    printf("Received from %s:\n%s\n", inet_ntoa(client_addr.sin_addr), buffer);

    // === PARSE METHOD AND PATH ===
    char method[16] = {0};  // GET / POST
    char path[256] = {0};   // something like "/" or "/submit"
    char version[16] = {0}; // like 1.1 etc

    // Extract "GET" and "/submit" from "GET /submit HTTP/1.1"
    sscanf(buffer, "%15s %255s %15s", method, path, version);

    printf("Parsed -> Method: '%s' , Path: '%s'\n", method, path);
    // GET /
    if (strcmp(method, "GET") == 0 && strcmp(path, "/") == 0)
    {
        send_response(client_fd, 200, "OK", "text/html",
                      "<h1>Home</h1><p>Welcome!</p>");
    }
    // POST /submit
    else if (strcmp(method, "POST") == 0 && strcmp(path, "/submit") == 0)
    {
        // Find body after \r\n\r\n
        char *body = strstr(buffer, "\r\n\r\n");
        if (body)
        {
            body += 4; // Skip past the blank line
        }

        char response_body[BUFFER_SIZE];
        snprintf(response_body, sizeof(response_body),
                 "<h1>Received POST</h1>"
                 "<p>You sent: <code>%s</code></p>"
                 "<a href='/'>Go home</a>",
                 body ? body : "(empty)");

        send_response(client_fd, 200, "OK", "text/html", response_body);
    }
    // 404 - Not Found
    else
    {
        send_response(client_fd, 404, "Not Found", "text/html",
                      "<h1>404</h1><p>Page not found</p>");
    }
    close(client_fd);
}
