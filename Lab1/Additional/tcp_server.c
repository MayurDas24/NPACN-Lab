#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, new_sock;
    struct sockaddr_in server, client;
    socklen_t len;

    char buffer[50];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));
    listen(sockfd, 5);

    printf("TCP Server waiting for client...\n");

    len = sizeof(client);
    new_sock = accept(sockfd, (struct sockaddr*)&client, &len);

    // Display client's details
    printf("\n===== Client Details (TCP) =====\n");
    printf("Client IP Address   : %s\n", inet_ntoa(client.sin_addr));
    printf("Client Port Number  : %d\n", ntohs(client.sin_port));
    printf("Client Socket Addr  : { family = AF_INET, IP = %s, Port = %d }\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));
    printf("=================================\n");

    // Simple communication (optional)
    recv(new_sock, buffer, sizeof(buffer), 0);
    printf("\nMessage from client: %s\n", buffer);

    close(new_sock);
    close(sockfd);
    return 0;
}