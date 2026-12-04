
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool isPalindrome(const string& w) {
    for (size_t i = 0; i < w.size() / 2; i++) {
        if (tolower((unsigned char)w[i]) !=
            tolower((unsigned char)w[w.size() - 1 - i]))
            return false;
    }
    return true;
}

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

    BOOL reuse = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
        (const char*)&reuse, sizeof(reuse));

    sockaddr_in local;
    memset(&local, 0, sizeof(local));
    local.sin_family = AF_INET;
    local.sin_port = htons(180);
    local.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cout << "bind: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "listen: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }
    cout << "Server is waiting for clients on port 1280..." << endl;

    while (true) {
        sockaddr_in remote;
        int size = sizeof(remote);

        SOCKET s2 = accept(s, (sockaddr*)&remote, &size);
        if (s2 == INVALID_SOCKET) {
            cout << "accept: " << WSAGetLastError() << endl;
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &remote.sin_addr, ip, sizeof(ip));
        cout << "Client connected: " << ip << ":"
            << ntohs(remote.sin_port) << endl;

        char buf[255];
        int n;
        while ((n = recv(s2, buf, sizeof(buf) - 1, 0)) > 0) {
            buf[n] = '\0';                 
            string word(buf);

            while (!word.empty() &&
                (word.back() == '\r' || word.back() == '\n'))
                word.pop_back();

            string answer = isPalindrome(word) ? "Palindrom" : "Ne palindrom";
            send(s2, answer.c_str(), (int)answer.size(), 0);

            cout << "Received: \"" << word << "\" -> " << answer << endl;
        }

        if (n == SOCKET_ERROR)
            cout << "recv: " << WSAGetLastError() << endl;
        cout << "Client disconnected" << endl;

        closesocket(s2);
    }

    closesocket(s);
    WSACleanup();
    return 0;
}