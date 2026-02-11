#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 1024

int main() {
    int sockfd;
    struct sockaddr_in server;
    socklen_t len;
    char filename[100], buffer[MAX];
    char str1[100], str2[100];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    printf("Enter filename: ");
    scanf("%s", filename);

    sendto(sockfd, filename, sizeof(filename), 0,
           (struct sockaddr*)&server, len);

    recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);

    if(strcmp(buffer, "File not present") == 0) {
        printf("Server: %s\n", buffer);
        close(sockfd);
        return 0;
    }

    printf("Server: %s\n", buffer);

    while(1) {
        int choice;
        printf("\nMENU:\n1. Search\n2. Replace\n3. Reorder\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        sendto(sockfd, &choice, sizeof(choice), 0,
               (struct sockaddr*)&server, len);

        if(choice == 1) {
            printf("Enter string to search: ");
            scanf("%s", str1);
            sendto(sockfd, str1, sizeof(str1), 0,
                   (struct sockaddr*)&server, len);

            int count;
            recvfrom(sockfd, &count, sizeof(count), 0, NULL, NULL);

            if(count > 0)
                printf("String occurs %d times\n", count);
            else {
                recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
                printf("%s\n", buffer);
            }
        }
        else if(choice == 2) {
            printf("Enter string to replace: ");
            scanf("%s", str1);
            printf("Enter new string: ");
            scanf("%s", str2);

            sendto(sockfd, str1, sizeof(str1), 0,
                   (struct sockaddr*)&server, len);
            sendto(sockfd, str2, sizeof(str2), 0,
                   (struct sockaddr*)&server, len);

            recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
            printf("%s\n", buffer);
        }
        else if(choice == 3) {
            recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
            printf("%s\n", buffer);
        }
        else if(choice == 4) {
            printf("Exiting...\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}