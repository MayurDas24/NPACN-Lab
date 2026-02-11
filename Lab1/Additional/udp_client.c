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
    struct sockaddr_in server;
    char msg[50];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter message for server: ");
    scanf("%s", msg);

    sendto(sockfd, msg, sizeof(msg), 0,
           (struct sockaddr*)&server, sizeof(server));

    close(sockfd);
    return 0;
}