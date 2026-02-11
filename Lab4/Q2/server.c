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
    char hostname[100], file_host[100], file_ip[100];
    char response[100];
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    printf("DNS Server listening on port %d...\n", PORT);

    addr_size = sizeof(client_addr);
    new_sock = accept(sockfd, (struct sockaddr*)&client_addr, &addr_size);

    int n = recv(new_sock, hostname, sizeof(hostname)-1, 0);
    hostname[n] = '\0';

    printf("Received hostname: %s\n", hostname);

    fp = fopen("database.txt", "r");
    if (fp == NULL) {
        char *err = "Server Error: database.txt not found";
        send(new_sock, err, strlen(err), 0);
        close(new_sock);
        close(sockfd);
        return 0;
    }

    int found = 0;

    while (fscanf(fp, "%s %s", file_host, file_ip) != EOF) {
        if (strcmp(file_host, hostname) == 0) {
            strcpy(response, file_ip);
            found = 1;
            break;
        }
    }

    if (!found) {
        strcpy(response, "Domain not found");
    }

    send(new_sock, response, strlen(response) + 1, 0);

    fclose(fp);
    close(new_sock);
    close(sockfd);
    return 0;
}