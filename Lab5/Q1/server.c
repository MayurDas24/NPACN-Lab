#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXLINE 4096
#define SERV_PORT 3000
#define LISTENQ 5

int main()
{
    int listenfd, connfd;
    socklen_t clilen;
    char buf1[MAXLINE], buf2[MAXLINE];
    struct sockaddr_in cliaddr1, cliaddr2, servaddr;

    // Create socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(SERV_PORT);

    bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(listenfd, LISTENQ);

    printf("Server running... waiting for connections...\n");

    // -------- ACCEPT CLIENT 1 --------
    clilen = sizeof(cliaddr1);
    int connfd1 = accept(listenfd, (struct sockaddr *)&cliaddr1, &clilen);
    printf("Client 1 connected.\n");

    int n1 = recv(connfd1, buf1, MAXLINE, 0);
    buf1[n1] = '\0';
    printf("Received from client 1: %s\n", buf1);

    // -------- ACCEPT CLIENT 2 --------
    clilen = sizeof(cliaddr2);
    int connfd2 = accept(listenfd, (struct sockaddr *)&cliaddr2, &clilen);
    printf("Client 2 connected.\n");

    int n2 = recv(connfd2, buf2, MAXLINE, 0);
    buf2[n2] = '\0';
    printf("Received from client 2: %s\n", buf2);

    // -------- APPEND TO FILE ONCE (CORRECT WAY) --------
    FILE *fp = fopen("manipal.txt", "a");
    if (fp == NULL) {
        perror("File open error");
        exit(1);
    }

    fprintf(fp, " %s %s", buf1, buf2);
    fclose(fp);

    // -------- DISPLAY FINAL OUTPUT (AS PER LAB) --------
    printf("\n----- FINAL OUTPUT -----\n");
    printf("Manipal %s %s\n", buf1, buf2);

    printf("Client 1 Socket Address: %s:%d\n",
           inet_ntoa(cliaddr1.sin_addr),
           ntohs(cliaddr1.sin_port));

    printf("Client 2 Socket Address: %s:%d\n",
           inet_ntoa(cliaddr2.sin_addr),
           ntohs(cliaddr2.sin_port));

    // -------- CHECK FOR 3RD CLIENT --------
    clilen = sizeof(servaddr);
    connfd = accept(listenfd, (struct sockaddr *)&servaddr, &clilen);

    if (connfd > 0) {
        printf("\nMore than 2 clients connected. Terminating session.\n");
        send(connfd, "terminate session", strlen("terminate session"), 0);
        close(connfd);
    }

    close(connfd1);
    close(connfd2);
    close(listenfd);

    return 0;
}