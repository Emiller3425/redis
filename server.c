#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>

// struct sockaddr_in {
//     uint16_t sin_family; // AF_NET
//     uint16_t sin_port; // port in big-endian
//     struct in_addr sin_addr; // IPv4
// };

// struct in_addr {
//     uint32_t s_addr; // IPv4 in big-edian
// };

void server_kill(char * error) {
    int err = errno;
    printf("[%d] %s\n", err, error);
    abort();
}

static void read_write(int connfd) {
    char rbuff[64] = {};
    ssize_t n = read(connfd, rbuff, sizeof(rbuff) - 1);
    if (n < 0) {
        server_kill((char*)"read() error");
        return;
    }
    printf("Client says: %s\n", rbuff);
    char wbuff[] = "world";
    write(connfd, wbuff, strlen(wbuff));
}

int main() {
    // create socket
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));
    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234); // port
    addr.sin_addr.s_addr = htonl(0); // wildcard IP 0.0.0.0
    int rv = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (rv) {
        server_kill((char*)"bind()");
    }
    // listen
    rv = listen(fd, SOMAXCONN);
    if (rv) {
        server_kill((char*)"listen");
    }

    // accept and process connecttions
    while (1) {
        // accept
        struct sockaddr_in client_addr = {};
        socklen_t addrlen = sizeof(client_addr);
        int connfd = accept(fd, (struct sockaddr *)&client_addr, &addrlen);
        if (connfd < 0) {
            continue; // error
        }

        // do something
        read_write(connfd);
        close(connfd);
    }
    return -1;
}