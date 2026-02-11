#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    pid_t pid;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("Connected to server!\n");

    pid = fork();

    if (pid > 0) {   // Parent Process → SENDS messages
        printf("\n[CLIENT PARENT] PID = %d, PPID = %d\n", getpid(), getppid());

        while (1) {
            printf("Client: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            write(sock, buffer, strlen(buffer));

            if (strncmp(buffer, "bye", 3) == 0)
                break;
        }
    }
    else if (pid == 0) {  // Child Process → RECEIVES messages
        printf("\n[CLIENT CHILD] PID = %d, PPID = %d\n", getpid(), getppid());

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes = read(sock, buffer, BUFFER_SIZE);
            if (bytes <= 0) break;

            printf("\nServer: %s", buffer);

            if (strncmp(buffer, "bye", 3) == 0)
                break;
        }
    }

    close(sock);
    return 0;
}