#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    int total_seats[2] = {50, 50};
    int booked_seats[2] = {0, 0};

    char buffer[1024] = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is running... Waiting for clients...\n");

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Send seat availability to client
        char msg[200];
        sprintf(msg,
        "Available Seats:\n1. Mumbai-Delhi: %d\n2. Chennai-Bangalore: %d\n",
        total_seats[0] - booked_seats[0],
        total_seats[1] - booked_seats[1]);

        send(new_socket, msg, strlen(msg), 0);

        // Receive route choice and seats requested
        int route, seats;
        read(new_socket, buffer, 1024);
        sscanf(buffer, "%d %d", &route, &seats);

        route--; // Convert to 0-based index

        if (route < 0 || route > 1) {
            char *invalid = "Invalid route selected. Terminating session.\n";
            send(new_socket, invalid, strlen(invalid), 0);
            close(new_socket);
            continue;
        }

        int available = total_seats[route] - booked_seats[route];

        if (seats <= available) {
            booked_seats[route] += seats;
            char success[100];
            sprintf(success, "Booking successful! %d seats booked.\n", seats);
            send(new_socket, success, strlen(success), 0);
        } else {
            char *fail = "Requested seats unavailable. Terminating session.\n";
            send(new_socket, fail, strlen(fail), 0);
        }

        close(new_socket);
    }

    return 0;
}