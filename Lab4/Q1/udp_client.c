#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8081

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    int option;
    char buffer[1024];
    socklen_t addr_size;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Choose option:\n");
    printf("1. Registration Number\n");
    printf("2. Student Name\n");
    printf("3. Subject Code\n");
    printf("Enter choice: ");
    scanf("%d", &option);

    sendto(sockfd, &option, sizeof(option), 0,
           (struct sockaddr*)&server_addr, sizeof(server_addr));

    addr_size = sizeof(server_addr);
    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr*)&server_addr, &addr_size);

    printf("Server Response: %s\n", buffer);

    close(sockfd);
    return 0;
}