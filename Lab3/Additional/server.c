#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 1);

    printf("Calculator Server running on port %d...\n", PORT);

    addr_size = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = read(client_fd, buffer, BUFFER_SIZE - 1);
        buffer[bytes] = '\0';

        int choice;
        sscanf(buffer, "%d", &choice);

        if (choice == 4) {
            printf("Client exited.\n");
            break;
        }

        if (choice == 1) { // Add/Subtract two integers
            int a, b;
            read(client_fd, buffer, BUFFER_SIZE);
            sscanf(buffer, "%d %d", &a, &b);

            int sum = a + b;
            int diff = a - b;

            sprintf(buffer, "Addition = %d\nSubtraction = %d\n", sum, diff);
            write(client_fd, buffer, strlen(buffer));
        }

        else if (choice == 2) { // Find x in linear equation ax + b = 0
            int a, b;
            read(client_fd, buffer, BUFFER_SIZE);
            sscanf(buffer, "%d %d", &a, &b);

            if (a == 0) {
                sprintf(buffer, "Invalid equation (a cannot be 0)\n");
            } else {
                float x = (float)(-b) / a;
                sprintf(buffer, "Value of x = %.2f\n", x);
            }
            write(client_fd, buffer, strlen(buffer));
        }

        else if (choice == 3) { // Matrix multiplication
            int r1, c1, r2, c2;
            read(client_fd, buffer, BUFFER_SIZE);
            sscanf(buffer, "%d %d %d %d", &r1, &c1, &r2, &c2);

            int A[r1][c1], B[r2][c2], C[r1][c2];

            for (int i = 0; i < r1; i++)
                for (int j = 0; j < c1; j++)
                    read(client_fd, &A[i][j], sizeof(int));

            for (int i = 0; i < r2; i++)
                for (int j = 0; j < c2; j++)
                    read(client_fd, &B[i][j], sizeof(int));

            // Multiply matrices
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c2; j++) {
                    C[i][j] = 0;
                    for (int k = 0; k < c1; k++)
                        C[i][j] += A[i][k] * B[k][j];
                }
            }

            write(client_fd, C, sizeof(C));
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}