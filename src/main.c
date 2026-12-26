#include <stdlib.h>
#include <stdio.h>
/* perror */

#include <err.h>
/* err() */

#include <string.h>
/* memset() */

#include <sys/socket.h>
/* socket(), bind(), listen(), accept(), */

#include <arpa/inet.h>
/* inet_pton() */

#include <sys/types.h>
#include <unistd.h>
/* close() */

#include "types.h"
/* Integer typdef uint32.. to u32..=i8 */

#define PORT 8080
#define BUFF_SIZE 100
#define NO_FLAG 0

i32 handle_client(i32 client_socket){
    ssize_t n;
    u8 buff[BUFF_SIZE]; /* buffer for client data */

    while(1){
        memset(&buff, 0, sizeof(buff));

        n = recv(client_socket, &buff, BUFF_SIZE - 1, NO_FLAG);
        if (n < 0){
            perror("recv(client)");
            return EXIT_FAILURE;
        }
        if (n == 0){
            printf("[Log] - Connection closed succesfully!\n");
            break;
        }
        printf("%s", buff);
    }
  return EXIT_SUCCESS;
}

int main(void){
    struct sockaddr_in addr;
    ssize_t err_code;
    i32 server_fd, new_socket, bind_res;
    socklen_t addr_len = sizeof(addr);

    /* Create socket */
    if ((server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) == -1){
        err(EXIT_FAILURE, "socket");
    };

    /*  Cleaning and populating struct */
    memset(&addr, 0, addr_len);
    addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        err(EXIT_FAILURE, "inetpton");
    }
    addr.sin_port = htons(PORT);

    /* Binding socket */
    if (( bind_res = bind(server_fd, (struct sockaddr *) &addr, addr_len)) == -1){
        err(EXIT_FAILURE, "bind");
    }

    /* listening for current connections */
    if ((err_code = listen(server_fd, 1)) == -1){
        err(EXIT_FAILURE, "listen");
    }
    printf("[Log] - Server opened at localhost:8080\n");

    while(1){
        printf("[Log] - Server waiting...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr*) &addr, &addr_len)) == -1){
            err(EXIT_FAILURE, "accept");
        }
        printf("[Log] - Client connected\n");

        err_code = handle_client(new_socket);
        /* ignored for now */
    }


    /* Close server socket and client(s) socket(s) */
    close(server_fd);
    close(new_socket);

    return EXIT_SUCCESS;
}
