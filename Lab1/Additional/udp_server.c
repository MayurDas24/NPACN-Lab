#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd;
    struct sockaddr_in server, client;
    socklen_t len;
    char buffer[50];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP Server waiting for message...\n");

    len = sizeof(client);

    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr*)&client, &len);

    // Display client's details
    printf("\n===== Client Details (UDP) =====\n");
    printf("Client IP Address   : %s\n", inet_ntoa(client.sin_addr));
    printf("Client Port Number  : %d\n", ntohs(client.sin_port));
    printf("Client Socket Addr  : { family = AF_INET, IP = %s, Port = %d }\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));
    printf("=================================\n");

    printf("\nMessage from client: %s\n", buffer);

    close(sockfd);
    return 0;
}