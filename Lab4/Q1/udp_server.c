#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8081

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    int option;
    char response[1024];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("UDP Server waiting...\n");

    addr_size = sizeof(client_addr);
    recvfrom(sockfd, &option, sizeof(option), 0,
              (struct sockaddr*)&client_addr, &addr_size);

    pid_t pid = fork();

    if (pid == 0) {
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

        sendto(sockfd, response, strlen(response), 0,
               (struct sockaddr*)&client_addr, addr_size);
        exit(0);
    }

    close(sockfd);
    return 0;
}