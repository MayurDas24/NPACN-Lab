#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ctype.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Sort characters in ascending order (for digits)
void sort_ascending(char arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (arr[i] > arr[j]) {
                char temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Sort characters in descending order (for letters)
void sort_descending(char arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (arr[i] < arr[j]) {
                char temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];

    // Create TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 1);

    printf("Server waiting for connection on port %d...\n", PORT);

    addr_size = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size);

    printf("Client connected!\n");

    // Read string properly (no garbage characters)
    memset(buffer, 0, BUFFER_SIZE);
    int bytes = read(client_fd, buffer, BUFFER_SIZE - 1);
    buffer[bytes] = '\0';

    printf("Received from client: %s\n", buffer);

    char digits[BUFFER_SIZE], letters[BUFFER_SIZE];
    int d_count = 0, l_count = 0;

    // Separate digits and letters
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (isdigit(buffer[i])) {
            digits[d_count++] = buffer[i];
        } 
        else if (isalpha(buffer[i])) {
            letters[l_count++] = buffer[i];
        }
    }

    digits[d_count] = '\0';
    letters[l_count] = '\0';

    pid_t pid = fork();

    if (pid == 0) {  // CHILD PROCESS → Sort digits (ascending)
        sort_ascending(digits, d_count);

        printf("Output at the child process of the server: %s\n", digits);

        char result[BUFFER_SIZE];
        sprintf(result, "Child PID: %d\nSorted Digits (Ascending): %s\n\n",
                getpid(), digits);

        write(client_fd, result, strlen(result));
    }
    else {  // PARENT PROCESS → Sort letters (descending)
        sort_descending(letters, l_count);

        printf("Output at the parent process of the server: %s\n", letters);

        char result[BUFFER_SIZE];
        sprintf(result, "Parent PID: %d\nSorted Letters (Descending): %s\n\n",
                getpid(), letters);

        write(client_fd, result, strlen(result));
    }

    close(client_fd);
    close(server_fd);
    return 0;
}