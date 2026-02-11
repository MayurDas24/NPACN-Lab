#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 1024

void reorder_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if(!fp) return;

    char data[MAX];
    int n = fread(data, 1, MAX-1, fp);
    data[n] = '\0';
    fclose(fp);

    // Sort characters (ASCII order)
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(data[i] > data[j]) {
                char t = data[i];
                data[i] = data[j];
                data[j] = t;
            }

    fp = fopen(filename, "w");
    fwrite(data, 1, n, fp);
    fclose(fp);
}

int main() {
    int sockfd, new_sock;
    struct sockaddr_in server, client;
    socklen_t len;

    char filename[100], str1[100], str2[100];
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));
    listen(sockfd, 5);

    printf("TCP File Server waiting...\n");

    len = sizeof(client);
    new_sock = accept(sockfd, (struct sockaddr*)&client, &len);

    // Receive filename
    recv(new_sock, filename, sizeof(filename), 0);

    FILE *fp = fopen(filename, "r");
    if(!fp) {
        strcpy(buffer, "File not present");
        send(new_sock, buffer, sizeof(buffer), 0);
        close(new_sock);
        close(sockfd);
        return 0;
    }

    strcpy(buffer, "File found");
    send(new_sock, buffer, sizeof(buffer), 0);

    while(1) {
        int choice;
        recv(new_sock, &choice, sizeof(choice), 0);

        if(choice == 1) { // SEARCH
            recv(new_sock, str1, sizeof(str1), 0);

            fp = fopen(filename, "r");
            int count = 0;
            char word[100];

            while(fscanf(fp, "%s", word) != EOF) {
                if(strcmp(word, str1) == 0)
                    count++;
            }
            fclose(fp);

            if(count > 0)
                send(new_sock, &count, sizeof(count), 0);
            else {
                strcpy(buffer, "String not found");
                send(new_sock, buffer, sizeof(buffer), 0);
            }
        }
        else if(choice == 2) { // REPLACE
            recv(new_sock, str1, sizeof(str1), 0);
            recv(new_sock, str2, sizeof(str2), 0);

            fp = fopen(filename, "r");
            FILE *temp = fopen("temp.txt", "w");

            int replaced = 0;
            char word[100];

            while(fscanf(fp, "%s", word) != EOF) {
                if(strcmp(word, str1) == 0) {
                    fprintf(temp, "%s ", str2);
                    replaced = 1;
                } else {
                    fprintf(temp, "%s ", word);
                }
            }

            fclose(fp);
            fclose(temp);

            remove(filename);
            rename("temp.txt", filename);

            if(replaced)
                strcpy(buffer, "String replaced");
            else
                strcpy(buffer, "String not found");

            send(new_sock, buffer, sizeof(buffer), 0);
        }
        else if(choice == 3) { // REORDER
            reorder_file(filename);
            strcpy(buffer, "File reordered in ASCII order");
            send(new_sock, buffer, sizeof(buffer), 0);
        }
        else if(choice == 4) { // EXIT
            break;
        }
    }

    close(new_sock);
    close(sockfd);
    return 0;
}