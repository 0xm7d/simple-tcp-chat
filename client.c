// client.c
// Basic TCP client: connects to server and sends messages.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 12345
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Server address setup
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(sock);
        exit(1);
    }
    printf("Connected to server.\n");

    // Communication loop
    while (1) {
        printf("You: ");
        if (!fgets(buffer, BUF_SIZE, stdin)) break;
        send(sock, buffer, strlen(buffer), 0);

        // get reply
        memset(buffer, 0, BUF_SIZE);
        int bytes = recv(sock, buffer, BUF_SIZE, 0);
        if (bytes <= 0) break;
        printf("%s\n", buffer);
    }

    printf("Disconnected.\n");
    close(sock);
    return 0;
}
