#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "192.168.4.1"
#define SERVER_PORT 12345
#define BUFFER_SIZE 128

int main() {
    WSADATA wsa_data;
    struct sockaddr_in server_addr;

    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        fprintf(stderr, "WSAStartup failed.\n");
        return 1;
    }

    SOCKET client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    
    if (client_socket == INVALID_SOCKET) {
        fprintf(stderr, "Could not create socket : %d", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    InetPton(AF_INET, SERVER_IP, &server_addr.sin_addr.s_addr);

    char message[BUFFER_SIZE] = "Hello from UDP client!";

    if (sendto(client_socket, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        fprintf(stderr, "sendto failed with error: %d", WSAGetLastError());
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }

    printf("Message sent successfully.\n");

    closesocket(client_socket);
    WSACleanup();

    return 0;
}
