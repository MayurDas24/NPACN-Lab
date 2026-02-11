#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

void sort_asc(int arr[], int n) {
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] > arr[j]) {
                int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            }
}

void sort_desc(int arr[], int n) {
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] < arr[j]) {
                int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            }
}

int main() {
    int sockfd, new_sock;
    struct sockaddr_in server, client;
    socklen_t len;
    int n, choice, x;
    int arr[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));
    listen(sockfd, 5);

    printf("Server waiting for client...\n");

    len = sizeof(client);
    new_sock = accept(sockfd, (struct sockaddr*)&client, &len);

    while(1) {
        // Receive number of elements
        recv(new_sock, &n, sizeof(n), 0);
        if(n == 0) break;

        // Receive array
        recv(new_sock, arr, sizeof(int)*n, 0);

        // Receive choice
        recv(new_sock, &choice, sizeof(choice), 0);

        if(choice == 1) { // SEARCH
            recv(new_sock, &x, sizeof(x), 0);
            int pos = -1;
            for(int i=0;i<n;i++) {
                if(arr[i] == x) {
                    pos = i+1;
                    break;
                }
            }
            send(new_sock, &pos, sizeof(pos), 0);
        }
        else if(choice == 2) { // SORT ASC
            sort_asc(arr, n);
            send(new_sock, arr, sizeof(int)*n, 0);
        }
        else if(choice == 3) { // SORT DESC
            sort_desc(arr, n);
            send(new_sock, arr, sizeof(int)*n, 0);
        }
        else if(choice == 4) { // SPLIT ODD/EVEN
            int odd[MAX], even[MAX];
            int oc=0, ec=0;

            for(int i=0;i<n;i++) {
                if(arr[i] % 2 == 0)
                    even[ec++] = arr[i];
                else
                    odd[oc++] = arr[i];
            }

            send(new_sock, &oc, sizeof(oc), 0);
            send(new_sock, odd, sizeof(int)*oc, 0);

            send(new_sock, &ec, sizeof(ec), 0);
            send(new_sock, even, sizeof(int)*ec, 0);
        }
    }

    close(new_sock);
    close(sockfd);
    return 0;
}