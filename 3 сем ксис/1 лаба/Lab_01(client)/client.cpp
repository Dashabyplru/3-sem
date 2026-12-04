// Отправляет слова серверу и выводит ответ (палиндром или нет).
// Пустая строка - выход.

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <cstring>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "WSAStartup: error" << endl;
        return 1;
    }


    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) {
        cout << "socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in peer;
    memset(&peer, 0, sizeof(peer));
    peer.sin_family = AF_INET;
    peer.sin_port = htons(1280);
    inet_pton(AF_INET, "127.0.0.1", &peer.sin_addr);


    if (connect(s, (sockaddr*)&peer, sizeof(peer)) == SOCKET_ERROR) {
        cout << "connect: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }
    cout << "Connected to server" << endl;


    char buf[255], b[255];
    while (true) {
        cout << "Enter a word (empty line - exit): ";

        if (!cin.getline(buf, sizeof(buf)) || buf[0] == '\0')
            break;

        send(s, buf, (int)strlen(buf), 0);

        int n = recv(s, b, sizeof(b) - 1, 0);
        if (n <= 0) {
            cout << "Connection lost" << endl;
            break;
        }
        b[n] = '\0';
        cout << "Server: " << b << endl;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}