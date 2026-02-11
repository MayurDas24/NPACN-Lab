#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd;
    struct sockaddr_in server;
    int n, choice, x;
    int arr[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sockfd, (struct sockaddr*)&server, sizeof(server));

    while(1) {
        printf("\nEnter number of elements (0 to exit): ");
        scanf("%d", &n);
        send(sockfd, &n, sizeof(n), 0);

        if(n == 0) break;

        printf("Enter %d integers:\n", n);
        for(int i=0;i<n;i++)
            scanf("%d", &arr[i]);

        send(sockfd, arr, sizeof(int)*n, 0);

        printf("\nChoose operation:\n");
        printf("1. Search\n");
        printf("2. Sort Ascending\n");
        printf("3. Sort Descending\n");
        printf("4. Split Odd/Even\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        send(sockfd, &choice, sizeof(choice), 0);

        if(choice == 1) {
            printf("Enter number to search: ");
            scanf("%d", &x);
            send(sockfd, &x, sizeof(x), 0);

            int pos;
            recv(sockfd, &pos, sizeof(pos), 0);

            if(pos == -1)
                printf("Number not found.\n");
            else
                printf("Number found at position %d\n", pos);
        }
        else if(choice == 2 || choice == 3) {
            int res[MAX];
            recv(sockfd, res, sizeof(int)*n, 0);

            printf("Result: ");
            for(int i=0;i<n;i++)
                printf("%d ", res[i]);
            printf("\n");
        }
        else if(choice == 4) {
            int oc, ec;
            int odd[MAX], even[MAX];

            recv(sockfd, &oc, sizeof(oc), 0);
            recv(sockfd, odd, sizeof(int)*oc, 0);

            recv(sockfd, &ec, sizeof(ec), 0);
            recv(sockfd, even, sizeof(int)*ec, 0);

            printf("Odd numbers: ");
            for(int i=0;i<oc;i++)
                printf("%d ", odd[i]);

            printf("\nEven numbers: ");
            for(int i=0;i<ec;i++)
                printf("%d ", even[i]);
            printf("\n");
        }
    }

    close(sockfd);
    return 0;
}