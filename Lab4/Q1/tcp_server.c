#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];
    int option;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    printf("TCP Server listening on port %d...\n", PORT);

    addr_size = sizeof(client_addr);
    new_sock = accept(sockfd, (struct sockaddr*)&client_addr, &addr_size);

    recv(new_sock, &option, sizeof(option), 0);
    printf("Received option: %d\n", option);

    pid_t pid = fork();

    if (pid == 0) { // Child process
        char response[1024];

        if (option == 1) {
            sprintf(response, "Name: Mayur Das, Address: Manipal | PID: %d", getpid());
        }
        else if (option == 2) {
            sprintf(response, "Dept: CSE, Sem: 5, Sec: A, Courses: CN, DBMS | PID: %d", getpid());
        }
        else if (option == 3) {
            sprintf(response, "Marks in CN: 85 | PID: %d", getpid());
        }
        else {
            strcpy(response, "Invalid Option");
        }

        send(new_sock, response, strlen(response), 0);
        exit(0);
    }

    close(new_sock);
    close(sockfd);
    return 0;
}