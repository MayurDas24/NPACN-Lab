#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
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
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char filename[256], buffer[BUFFER_SIZE];

    socklen_t addr_size = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("TCP File Server is running on port %d...\n", PORT);

    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    while (1) {
        memset(filename, 0, sizeof(filename));
        read(client_fd, filename, sizeof(filename));

        if (strcmp(filename, "stop") == 0) {
            printf("Client stopped.\n");
            break;
        }

        printf("Requested file: %s\n", filename);

        FILE *fp = fopen(filename, "r");

        if (fp == NULL) {
            strcpy(buffer, "File not found");
            write(client_fd, buffer, strlen(buffer));
            continue;
        }

        long size;
        int lines, alphabets, digits, spaces, others;

        analyze_file(fp, &size, &lines, &alphabets, &digits, &spaces, &others);

        // Send analysis
        sprintf(buffer, "SIZE=%ld\nLINES=%d\nALPHABETS=%d\nDIGITS=%d\nSPACES=%d\nOTHERS=%d\n",
                size, lines, alphabets, digits, spaces, others);
        write(client_fd, buffer, strlen(buffer));

        // Send file content
        while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
            write(client_fd, buffer, strlen(buffer));
        }

        fclose(fp);
    }

    close(client_fd);
    close(server_fd);
    return 0;
}