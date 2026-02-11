#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char filename[256], buffer[BUFFER_SIZE];

    socklen_t addr_size = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (1) {
        printf("\nEnter filename (or 'stop' to exit): ");
        scanf("%s", filename);

        sendto(sockfd, filename, strlen(filename), 0,
               (struct sockaddr*)&server_addr, addr_size);

        if (strcmp(filename, "stop") == 0)
            break;

        printf("\n----- SERVER RESPONSE -----\n");

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                                  (struct sockaddr*)&server_addr, &addr_size);
            buffer[bytes] = '\0';
            printf("%s", buffer);

            if (bytes < BUFFER_SIZE - 1)
                break;
        }

        printf("\n--------------------------\n");
    }

    close(sockfd);
    return 0;
}