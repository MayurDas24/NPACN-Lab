#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090
#define BUFFER_SIZE 1024

void analyze_file(FILE *fp, long *size, int *lines, int *alphabets, int *digits, int *spaces, int *others) {
    char ch;
    *size = 0;
    *lines = *alphabets = *digits = *spaces = *others = 0;

    while ((ch = fgetc(fp)) != EOF) {
        (*size)++;

        if (ch == '\n')
            (*lines)++;
        else if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
            (*alphabets)++;
        else if (ch >= '0' && ch <= '9')
            (*digits)++;
        else if (ch == ' ')
            (*spaces)++;
        else
            (*others)++;
    }

    rewind(fp);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    char filename[256], buffer[BUFFER_SIZE];

    socklen_t addr_size = sizeof(client_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("UDP File Server running on port %d...\n", PORT);

    while (1) {
        recvfrom(sockfd, filename, sizeof(filename), 0,
                 (struct sockaddr*)&client_addr, &addr_size);

        if (strcmp(filename, "stop") == 0) {
            printf("Client stopped.\n");
            break;
        }

        printf("Requested file: %s\n", filename);

        FILE *fp = fopen(filename, "r");

        if (fp == NULL) {
            strcpy(buffer, "File not found");
            sendto(sockfd, buffer, strlen(buffer), 0,
                   (struct sockaddr*)&client_addr, addr_size);
            continue;
        }

        long size;
        int lines, alphabets, digits, spaces, others;

        analyze_file(fp, &size, &lines, &alphabets, &digits, &spaces, &others);

        sprintf(buffer, "SIZE=%ld\nLINES=%d\nALPHABETS=%d\nDIGITS=%d\nSPACES=%d\nOTHERS=%d\n",
                size, lines, alphabets, digits, spaces, others);

        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr*)&client_addr, addr_size);

        while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
            sendto(sockfd, buffer, strlen(buffer), 0,
                   (struct sockaddr*)&client_addr, addr_size);
        }

        fclose(fp);
    }

    close(sockfd);
    return 0;
}