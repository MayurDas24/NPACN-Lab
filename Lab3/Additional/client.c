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
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    while (1) {
        printf("\nMENU:\n");
        printf("1. Add/Subtract two integers\n");
        printf("2. Find x in linear equation ax + b = 0\n");
        printf("3. Multiply two matrices\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        sprintf(buffer, "%d", choice);
        write(sock, buffer, strlen(buffer));

        if (choice == 4) {
            printf("Exiting...\n");
            break;
        }

        if (choice == 1) {
            int a, b;
            printf("Enter two integers: ");
            scanf("%d %d", &a, &b);
            sprintf(buffer, "%d %d", a, b);
            write(sock, buffer, strlen(buffer));

            read(sock, buffer, BUFFER_SIZE);
            printf("\nServer Result:\n%s", buffer);
        }

        else if (choice == 2) {
            int a, b;
            printf("Enter a and b for equation ax + b = 0: ");
            scanf("%d %d", &a, &b);
            sprintf(buffer, "%d %d", a, b);
            write(sock, buffer, strlen(buffer));

            read(sock, buffer, BUFFER_SIZE);
            printf("\nServer Result:\n%s", buffer);
        }

        else if (choice == 3) {
            int r1, c1, r2, c2;
            printf("Enter rows and columns of Matrix A: ");
            scanf("%d %d", &r1, &c1);
            printf("Enter rows and columns of Matrix B: ");
            scanf("%d %d", &r2, &c2);

            if (c1 != r2) {
                printf("Matrix multiplication not possible!\n");
                continue;
            }

            sprintf(buffer, "%d %d %d %d", r1, c1, r2, c2);
            write(sock, buffer, strlen(buffer));

            int A[r1][c1], B[r2][c2], C[r1][c2];

            printf("Enter elements of Matrix A:\n");
            for (int i = 0; i < r1; i++)
                for (int j = 0; j < c1; j++)
                    scanf("%d", &A[i][j]);

            printf("Enter elements of Matrix B:\n");
            for (int i = 0; i < r2; i++)
                for (int j = 0; j < c2; j++)
                    scanf("%d", &B[i][j]);

            write(sock, A, sizeof(A));
            write(sock, B, sizeof(B));

            read(sock, C, sizeof(C));

            printf("\nResultant Matrix:\n");
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c2; j++)
                    printf("%d ", C[i][j]);
                printf("\n");
            }
        }
    }

    close(sock);
    return 0;
}