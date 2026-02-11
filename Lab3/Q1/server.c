#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];
    pid_t pid;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 1);

    printf("Server waiting for connection on port %d...\n", PORT);

    addr_size = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    printf("Client connected!\n");

    pid = fork();

    if (pid > 0) {   // Parent Process → SENDS messages
        printf("\n[SERVER PARENT] PID = %d, PPID = %d\n", getpid(), getppid());

        while (1) {
            printf("Server: ");
            fgets(buffer, BUFFER_SIZE, stdin);
            write(client_fd, buffer, strlen(buffer));

            if (strncmp(buffer, "bye", 3) == 0)
                break;
        }
    }
    else if (pid == 0) {  // Child Process → RECEIVES messages
        printf("\n[SERVER CHILD] PID = %d, PPID = %d\n", getpid(), getppid());

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes = read(client_fd, buffer, BUFFER_SIZE);
            if (bytes <= 0) break;

            printf("\nClient: %s", buffer);

            if (strncmp(buffer, "bye", 3) == 0)
                break;
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}