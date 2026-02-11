#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BOOKS 100

// --------- BOOK STRUCTURE (SERVER SIDE) ----------
struct Book {
    int accession_no;
    char title[100];
    char author[100];
    int pages;
    char publisher[100];
};

struct Book database[MAX_BOOKS];
int book_count = 0;

// --------- FUNCTION DECLARATIONS ----------
void initialize_database();
void insert_book(struct Book b, char *response);
void delete_book(int acc_no, char *response);
void display_books(char *response);
void search_book_title(char *title, char *response);
void search_book_author(char *author, char *response);

// --------- MAIN SERVER ----------
int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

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

    printf("Server is running on port %d...\n", PORT);

    initialize_database();

    addr_size = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    printf("Client connected!\n");

    while (1) {
        int choice;
        struct Book temp;
        char response[4096] = "";

        read(client_fd, &choice, sizeof(choice));

        if (choice == 1) { // Insert
            read(client_fd, &temp, sizeof(temp));
            insert_book(temp, response);
        }
        else if (choice == 2) { // Delete
            int acc;
            read(client_fd, &acc, sizeof(acc));
            delete_book(acc, response);
        }
        else if (choice == 3) { // Display all
            display_books(response);
        }
        else if (choice == 4) { // Search by Title
            char title[100];
            read(client_fd, title, sizeof(title));
            search_book_title(title, response);
        }
        else if (choice == 5) { // Search by Author
            char author[100];
            read(client_fd, author, sizeof(author));
            search_book_author(author, response);
        }
        else if (choice == 6) { // Exit
            strcpy(response, "Server: Connection closed. Goodbye!");
            write(client_fd, response, sizeof(response));
            break;
        }

        write(client_fd, response, sizeof(response));
    }

    close(client_fd);
    close(server_fd);
    return 0;
}

// --------- HARDCODED INITIAL BOOKS ----------
void initialize_database() {
    struct Book b1 = {101, "Computer Networks", "Kurose", 700, "Pearson"};
    struct Book b2 = {102, "Operating System", "Galvin", 850, "Wiley"};
    struct Book b3 = {103, "C Programming", "Dennis Ritchie", 400, "BPB"};
    struct Book b4 = {104, "DBMS", "Navathe", 650, "McGraw Hill"};

    database[book_count++] = b1;
    database[book_count++] = b2;
    database[book_count++] = b3;
    database[book_count++] = b4;
}

// --------- INSERT ----------
void insert_book(struct Book b, char *response) {
    for (int i = 0; i < book_count; i++) {
        if (database[i].accession_no == b.accession_no) {
            strcpy(response, "Error: Accession number already exists!");
            return;
        }
    }
    database[book_count++] = b;
    strcpy(response, "Success: Book inserted successfully!");
}

// --------- DELETE ----------
void delete_book(int acc_no, char *response) {
    int found = 0;
    for (int i = 0; i < book_count; i++) {
        if (database[i].accession_no == acc_no) {
            found = 1;
            for (int j = i; j < book_count - 1; j++)
                database[j] = database[j + 1];
            book_count--;
            strcpy(response, "Success: Book deleted successfully!");
            return;
        }
    }
    strcpy(response, "Error: Book not found!");
}

// --------- DISPLAY ALL ----------
void display_books(char *response) {
    if (book_count == 0) {
        strcpy(response, "No books in database.");
        return;
    }

    strcpy(response, "----- BOOK DATABASE -----\n");
    for (int i = 0; i < book_count; i++) {
        char buffer[256];
        sprintf(buffer,
                "Acc No: %d | Title: %s | Author: %s | Pages: %d | Publisher: %s\n",
                database[i].accession_no,
                database[i].title,
                database[i].author,
                database[i].pages,
                database[i].publisher);
        strcat(response, buffer);
    }
}

// --------- SEARCH BY TITLE ----------
void search_book_title(char *title, char *response) {
    for (int i = 0; i < book_count; i++) {
        if (strcmp(database[i].title, title) == 0) {
            sprintf(response,
                    "Found: Acc No: %d | Title: %s | Author: %s | Pages: %d | Publisher: %s",
                    database[i].accession_no,
                    database[i].title,
                    database[i].author,
                    database[i].pages,
                    database[i].publisher);
            return;
        }
    }
    strcpy(response, "Error: Book with given title not found!");
}

// --------- SEARCH BY AUTHOR ----------
void search_book_author(char *author, char *response) {
    int found = 0;
    strcpy(response, "Books by this author:\n");

    for (int i = 0; i < book_count; i++) {
        if (strcmp(database[i].author, author) == 0) {
            found = 1;
            char buffer[256];
            sprintf(buffer,
                    "Acc No: %d | Title: %s | Pages: %d | Publisher: %s\n",
                    database[i].accession_no,
                    database[i].title,
                    database[i].pages,
                    database[i].publisher);
            strcat(response, buffer);
        }
    }

    if (!found)
        strcpy(response, "Error: Author not found!");
}