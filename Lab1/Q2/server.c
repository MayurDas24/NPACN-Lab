#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

int is_palindrome(char str[]) {
    int l = 0;
    int r = strlen(str) - 1;
    while (l < r) {
        if (str[l] != str[r])
            return 0;
        l++;
        r--;
    }
    return 1;
}

void count_vowels(char str[], int v[]) {
    for (int i = 0; i < 5; i++)
        v[i] = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c == 'a' || c == 'A') v[0]++;
        else if (c == 'e' || c == 'E') v[1]++;
        else if (c == 'i' || c == 'I') v[2]++;
        else if (c == 'o' || c == 'O') v[3]++;
        else if (c == 'u' || c == 'U') v[4]++;
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server, client;
    socklen_t len;
    char buffer[MAX];

    int length, pal;
    int vowels[5]; // a,e,i,o,u

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP Server is running...\n");

    len = sizeof(client);

    while (1) {
        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr*)&client, &len);

        printf("Received: %s\n", buffer);

        if (strcmp(buffer, "Halt") == 0) {
            printf("Server stopping...\n");
            break;
        }

        length = strlen(buffer);
        pal = is_palindrome(buffer);
        count_vowels(buffer, vowels);

        // Send results back to client
        sendto(sockfd, &pal, sizeof(pal), 0,
               (struct sockaddr*)&client, len);

        sendto(sockfd, &length, sizeof(length), 0,
               (struct sockaddr*)&client, len);

        sendto(sockfd, vowels, sizeof(vowels), 0,
               (struct sockaddr*)&client, len);
    }

    close(sockfd);
    return 0;
}