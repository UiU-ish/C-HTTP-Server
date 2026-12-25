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

#include "types.h"
/* Integer typdef uint32.. to u32..=i8 */

int main(void){
    // Crate socket
    i32 server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == -1){
        err(EXIT_FAILURE, "socket");
    }

    // Define ipv4 addr and port
    struct sockaddr_in addr = {0};

    // Clean and populate struct
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        perror("Error in inet_pton");
    }
    addr.sin_port = htons(8080);

    // binding socket
    i32 bfd = bind(server, (struct sockaddr *) &addr, sizeof(addr));
    if (bfd == -1){
        err(EXIT_FAILURE, "bind");
    }

    listen(server, 1);
    printf("[Log] - Server opened at localhost:8080\n");
    printf("Server waiting...\n");

    accept(server, NULL, NULL);
    printf("Client connected!\n");

    return EXIT_SUCCESS;
}
