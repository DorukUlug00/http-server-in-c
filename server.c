#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <sys/types.h>
#include <netdb.h>

int main() {

    struct addrinfo hints = {0}, *res;
    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_flags = AI_PASSIVE; // Prepares an address suitable for binding server socket
    getaddrinfo(NULL, "8080", &hints, &res); // makes res point to the address information that matches the requirement in hints 

    // socket(domain, type, protocol): creates an endpoint for network communication
    // We are using domain = AF_INET -- IPv4, type = SOCK_STREAM -- it is used for TCP, protocol = 0 to adapt according to the request.
    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd < 0) {
        perror("Socket error");
        exit(-1);
    }

    // bind function associates the socket with a local IP address and port
    int bind_result = bind(sockfd, res->ai_addr, res->ai_addrlen);

    printf("Bind result is: %d\n", bind_result);

    
    while (1){
        // Some kind of request must be received here
        printf("Waiting for request ... \n");
        sleep(1);
    }


}