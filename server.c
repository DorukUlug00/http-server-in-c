#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <sys/types.h>
#include <netdb.h>
#include <time.h>

int main() {

    struct addrinfo hints = {0}, *res;
    // Requirement Initialization
    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_flags = AI_PASSIVE; // Prepares an address suitable for binding server socket
    getaddrinfo(NULL, "8083", &hints, &res); // makes res point to the address information that matches the requirement in hints 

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

    if (bind_result < 0) {
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    int listen_result = listen(sockfd, 20);

    if (listen_result < 0) {
        perror("Listen error");
        exit(-1);
    }

    struct sockaddr_storage their_addr;
    socklen_t addr_size = sizeof(their_addr);
    
    
    while (1){
        // Some kind of request must be received here
        int client_fd = accept(sockfd, (struct sockaddr *)&their_addr, &addr_size);
        // client_fd: client file descripter, used to identify an open source like file, socket, etc.
        if (client_fd <= 0) {
            if (client_fd < 0) {
                perror("Accept Error");
            }
            close(client_fd);
            continue;
        }

        // sockfd = listening socket, accepts incoming connections
        // client_fd = connetced socket, exchanges data with the client

        printf("Client connected: %d\n", client_fd);
        printf("Waiting for request ... \n");
        
        struct timespec start, end;

        // RECEIVE REQUEST
        char buffer[1000];
        int request_result = recv(client_fd, &buffer, sizeof(buffer)-1, 0);
        
        // get start time
        clock_gettime(CLOCK_MONOTONIC, &start);

        if (request_result < 0) {
            perror("Could not receive request.");
            continue;
        }

        buffer[request_result] = '\0';
        printf("Received data: %s\n", buffer);

        char response[] =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 11\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Hello Doruk";

        // SEND RESPONSE
        int send_result = send(client_fd, response, sizeof(response)-1, 0);
        
        // get end time
        clock_gettime(CLOCK_MONOTONIC, &end);
        // calculate elapsed time
        double elapsed = (end.tv_sec - start.tv_sec)
                    + (end.tv_nsec - start.tv_nsec) / 1e9;

        printf("Elapsed time: %.3f ms\n", elapsed * 1000);

        printf("Send Result: %d\n", send_result);
        
    }
}