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
    int sockfd;
    struct sockaddr_in server, client;
    socklen_t len;
    char filename[100], buffer[MAX];
    char str1[100], str2[100];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP File Server running...\n");
    len = sizeof(client);

    recvfrom(sockfd, filename, sizeof(filename), 0,
             (struct sockaddr*)&client, &len);

    FILE *fp = fopen(filename, "r");
    if(!fp) {
        strcpy(buffer, "File not present");
        sendto(sockfd, buffer, sizeof(buffer), 0,
               (struct sockaddr*)&client, len);
        close(sockfd);
        return 0;
    }

    strcpy(buffer, "File found");
    sendto(sockfd, buffer, sizeof(buffer), 0,
           (struct sockaddr*)&client, len);

    while(1) {
        int choice;
        recvfrom(sockfd, &choice, sizeof(choice), 0,
                 (struct sockaddr*)&client, &len);

        if(choice == 1) {
            recvfrom(sockfd, str1, sizeof(str1), 0,
                     (struct sockaddr*)&client, &len);

            fp = fopen(filename, "r");
            int count = 0;
            char word[100];

            while(fscanf(fp, "%s", word) != EOF)
                if(strcmp(word, str1) == 0)
                    count++;

            fclose(fp);

            if(count > 0)
                sendto(sockfd, &count, sizeof(count), 0,
                       (struct sockaddr*)&client, len);
            else {
                strcpy(buffer, "String not found");
                sendto(sockfd, buffer, sizeof(buffer), 0,
                       (struct sockaddr*)&client, len);
            }
        }
        else if(choice == 2) {
            recvfrom(sockfd, str1, sizeof(str1), 0,
                     (struct sockaddr*)&client, &len);
            recvfrom(sockfd, str2, sizeof(str2), 0,
                     (struct sockaddr*)&client, &len);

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

            sendto(sockfd, buffer, sizeof(buffer), 0,
                   (struct sockaddr*)&client, len);
        }
        else if(choice == 3) {
            reorder_file(filename);
            strcpy(buffer, "File reordered in ASCII order");
            sendto(sockfd, buffer, sizeof(buffer), 0,
                   (struct sockaddr*)&client, len);
        }
        else if(choice == 4) {
            break;
        }
    }

    close(sockfd);
    return 0;
}