CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11

all: server

server: server.c handle_request.c
	$(CC) $(CFLAGS) -o server server.c handle_request.c

clean:
	rm -f server
