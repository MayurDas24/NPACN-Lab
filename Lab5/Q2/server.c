#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <ctype.h>

// Function to sort a string for anagram check
void sort_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (tolower(str[i]) > tolower(str[j])) {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
}

int are_anagrams(char *str1, char *str2) {
    if (strlen(str1) != strlen(str2)) return 0;
    sort_string(str1);
    sort_string(str2);
    return strcasecmp(str1, str2) == 0;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("Server listening on port 12345...\n");

    while (1) {
        addr_size = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

        // Display Time and Client Info
        time_t now = time(NULL);
        char *timestamp = ctime(&now);
        timestamp[strlen(timestamp)-1] = '\0'; // Remove newline
        printf("[%s] Connected to %s:%d\n", timestamp, inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive two strings separated by a space
        recv(client_fd, buffer, sizeof(buffer), 0);
        char s1[512], s2[512];
        sscanf(buffer, "%s %s", s1, s2);

        if (are_anagrams(s1, s2))
            strcpy(buffer, "Result: They ARE anagrams.");
        else
            strcpy(buffer, "Result: They ARE NOT anagrams.");

        send(client_fd, buffer, strlen(buffer), 0);
        close(client_fd);
    }
    return 0;
}