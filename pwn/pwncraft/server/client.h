#ifndef CLIENT__H
#define CLIENT__H 

#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdint.h>

#define MAX_MAP_SIZE    (64*64)

typedef struct {
    int8_t map[MAX_MAP_SIZE];
    uint64_t width;
    uint64_t height;
    pid_t pid;
    int client_fd;
    char ipstr[INET6_ADDRSTRLEN];
} Client;

int new_client(Client *c, int sockfd, int debug_mode);

void log_client(Client *c, char *fmt, ...);

void delete_client(Client *c);

#endif // !CLIENT__H
