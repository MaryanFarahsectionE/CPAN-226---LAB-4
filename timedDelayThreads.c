#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define sleep(x) Sleep(1000 * (x))
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#endif
#include <pthread.h>

// Author: Maryan Farah, N01674510

#define PORT 8080

typedef struct {
    SOCKET socket;
    int id;
} client_args_t;

void* thread_handle_client(void* arg) {
    client_args_t* args = (client_args_t*)arg;
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 13\r\nConnection: close\r\n\r\nHello Client!";

    printf("[Server] Handling client %d...\n", args->id);
    printf("[Server] Processing request for 5 seconds...\n");
    sleep(5);

    send(args->socket, message, (int)strlen(message), 0);
    printf("[Server] Response sent to client %d. Closing connection.\n", args->id);

#ifdef _WIN32
    closesocket(args->socket);
#else
    close(args->socket);
#endif
    free(args);
    return NULL;
}

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);
    int client_count = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    printf("Server listening on port %d...\n", PORT);
    printf("NOTE: This server is MULTITHREADED. It handles clients concurrently!\n\n");

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket != INVALID_SOCKET) {
            client_count++;
            client_args_t* args = malloc(sizeof(client_args_t));
            args->socket = client_socket;
            args->id = client_count;

            pthread_t thread;
            pthread_create(&thread, NULL, thread_handle_client, args);
            pthread_detach(thread);
        }
    }

#ifdef _WIN32
    closesocket(server_socket);
    WSACleanup();
#else
    close(server_socket);
#endif
    return 0;
}