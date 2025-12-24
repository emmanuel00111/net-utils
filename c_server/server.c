// c_server/server.c
// Step 1: TCP server that listens forever (Windows / MinGW64)

#define _WIN32_WINNT 0x0601
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int port = 9000;
    if (argc >= 2) port = atoi(argv[1]);

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    SOCKET listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons((u_short)port);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR) {
        printf("bind failed\n");
        closesocket(listen_fd);
        WSACleanup();
        return 1;
    }

    if (listen(listen_fd, 10) == SOCKET_ERROR) {
        printf("listen failed\n");
        closesocket(listen_fd);
        WSACleanup();
        return 1;
    }

    printf("Server listening on port %d\n", port);

    while (1) {
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);

    SOCKET client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == INVALID_SOCKET) {
        printf("accept failed\n");
        continue;
    }

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
    printf("Client connected: %s:%d\n", ip, ntohs(client_addr.sin_port));

    printf("Holding connection for 10 seconds...\n");
    Sleep(10000);   // 10 seconds
    
    char buf[1024];

    while (1) {
        int n = recv(client_fd, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            printf("Client disconnected\n");
            break;
        }
        buf[n] = '\0';
        printf("Received: %s\n", buf);

        send(client_fd, buf, n, 0); // echo back
    }

    closesocket(client_fd);


}


    // never reached
    closesocket(listen_fd);
    WSACleanup();
    return 0;
}
