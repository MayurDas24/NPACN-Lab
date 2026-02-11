#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char filename[256], buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    while (1) {
        printf("\nEnter filename (or 'stop' to exit): ");
        scanf("%s", filename);

        write(sock, filename, strlen(filename));

        if (strcmp(filename, "stop") == 0)
            break;

        printf("\n----- SERVER RESPONSE -----\n");

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes = read(sock, buffer, BUFFER_SIZE - 1);
            buffer[bytes] = '\0';
            printf("%s", buffer);

            if (bytes < BUFFER_SIZE - 1)
                break;
        }

        printf("\n--------------------------\n");
    }

    close(sock);
    return 0;
}