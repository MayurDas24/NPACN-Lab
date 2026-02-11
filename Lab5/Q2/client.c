#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int client_fd;
    struct sockaddr_in server_addr;
    char buffer[1024], s1[256], s2[256];

    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection Failed.\n");
        return 1;
    }

    printf("Connected to server successfully!\n");
    printf("Enter two strings (separated by space): ");
    scanf("%s %s", s1, s2);

    sprintf(buffer, "%s %s", s1, s2);
    send(client_fd, buffer, strlen(buffer), 0);

    memset(buffer, 0, sizeof(buffer));
    recv(client_fd, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    close(client_fd);
    return 0;
}