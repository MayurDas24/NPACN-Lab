#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

struct Book {
    int accession_no;
    char title[100];
    char author[100];
    int pages;
    char publisher[100];
};

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char response[4096];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    while (1) {
        int choice;
        struct Book b;

        printf("\n===== BOOK MENU =====\n");
        printf("1. Insert Book\n");
        printf("2. Delete Book\n");
        printf("3. Display All Books\n");
        printf("4. Search by Title\n");
        printf("5. Search by Author\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        write(sock, &choice, sizeof(choice));

        if (choice == 1) {
            printf("Enter Accession No: ");
            scanf("%d", &b.accession_no);
            getchar();

            printf("Enter Title: ");
            fgets(b.title, sizeof(b.title), stdin);
            b.title[strcspn(b.title, "\n")] = 0;

            printf("Enter Author: ");
            fgets(b.author, sizeof(b.author), stdin);
            b.author[strcspn(b.author, "\n")] = 0;

            printf("Enter Pages: ");
            scanf("%d", &b.pages);
            getchar();

            printf("Enter Publisher: ");
            fgets(b.publisher, sizeof(b.publisher), stdin);
            b.publisher[strcspn(b.publisher, "\n")] = 0;

            write(sock, &b, sizeof(b));
        }
        else if (choice == 2) {
            int acc;
            printf("Enter Accession No to delete: ");
            scanf("%d", &acc);
            write(sock, &acc, sizeof(acc));
        }
        else if (choice == 4) {
            char title[100];
            printf("Enter Title to search: ");
            getchar();
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;
            write(sock, title, sizeof(title));
        }
        else if (choice == 5) {
            char author[100];
            printf("Enter Author to search: ");
            getchar();
            fgets(author, sizeof(author), stdin);
            author[strcspn(author, "\n")] = 0;
            write(sock, author, sizeof(author));
        }

        read(sock, response, sizeof(response));
        printf("\nSERVER RESPONSE:\n%s\n", response);

        if (choice == 6)
            break;
    }

    close(sock);
    return 0;
}