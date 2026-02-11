#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd;
    struct sockaddr_in server;
    socklen_t len;
    char buffer[MAX];

    int pal, length;
    int vowels[5];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    while (1) {
        printf("\nEnter a string (Halt to exit): ");
        scanf("%s", buffer);

        sendto(sockfd, buffer, sizeof(buffer), 0,
               (struct sockaddr*)&server, len);

        if (strcmp(buffer, "Halt") == 0) {
            printf("Client stopping...\n");
            break;
        }

        recvfrom(sockfd, &pal, sizeof(pal), 0, NULL, NULL);
        recvfrom(sockfd, &length, sizeof(length), 0, NULL, NULL);
        recvfrom(sockfd, vowels, sizeof(vowels), 0, NULL, NULL);

        printf("\nResults from Server:\n");
        printf("Length of string: %d\n", length);

        if (pal)
            printf("Palindrome: YES\n");
        else
            printf("Palindrome: NO\n");

        printf("Vowel count:\n");
        printf("a/A: %d\n", vowels[0]);
        printf("e/E: %d\n", vowels[1]);
        printf("i/I: %d\n", vowels[2]);
        printf("o/O: %d\n", vowels[3]);
        printf("u/U: %d\n", vowels[4]);
    }

    close(sockfd);
    return 0;
}