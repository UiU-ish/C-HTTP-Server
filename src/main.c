#include <stdlib.h>
#include <stdio.h>
/* perror */
#include <err.h>
/* err() */

#include <string.h>
/* memset() */

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
/* inet_pton() */

#include <unistd.h>
/* close() */

#include "types.h"
/* Integer typdef uint32.. to u32..=i8 */

#define PORT 8080

int main(void){
    struct sockaddr_in addr;
    i32 server_fd, new_socket, bind_res;
    socklen_t addr_len = sizeof(addr);
    u8 buff[1024] = {0}; /* buffer for client msg*/

    // Crate socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) == -1){
        perror("[Log] - Server socket failed");
    };

    // Cleaning and populating struct
    memset(&addr, 0, addr_len);
    addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        perror("Error in inet_pton");
    }
    addr.sin_port = htons(PORT);

    // binding socket
    if (( bind_res = bind(server_fd, (struct sockaddr *) &addr, addr_len)) == -1){
        err(EXIT_FAILURE, "bind");
    }

    // listening for current connections
    listen(server_fd, 1);
    printf("[Log] - Server opened at localhost:8080\n");
    printf("[Log] - Server waiting...\n");

    if ((new_socket = accept(server_fd, (struct sockaddr*) &addr, &addr_len)) == -1){
        perror("A client connection failed");
    }
    printf("[Log] - Client connected\n");

    // Close server socket and client(s) socket(s)
    close(server_fd);
    close(new_socket);

    return EXIT_SUCCESS;
}
