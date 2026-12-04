#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <cstring>
#include <algorithm>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { WSACleanup(); return 1; }

    sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(1280);
    inet_pton(AF_INET, "127.0.0.1", &dest_addr.sin_addr);

    if (connect(s, (sockaddr*)&dest_addr, sizeof(dest_addr)) == SOCKET_ERROR) {
        cout << "Ошибка connect: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    cout << "Соединение с сервером установлено." << endl;

    while (true) {
        cout << "\nВведите фамилию автора (или нажмите Enter для выхода): ";
        string query;
        getline(cin, query);

        if (query.empty()) break;

        if (send(s, query.c_str(), query.length(), 0) == SOCKET_ERROR) {
            cout << "Ошибка отправки данных." << endl;
            break;
        }

        int netlen;
        int res = recv(s, (char*)&netlen, sizeof(netlen), 0);
        if (res != sizeof(netlen)) {
            cout << "Ошибка получения длины ответа." << endl;
            break;
        }
        int len = ntohl(netlen);

        string full_response = "";
        char buf[1024];
        int received = 0;

        while (received < len) {
            int bytes_to_read = min((int)sizeof(buf) - 1, len - received);
            int n = recv(s, buf, bytes_to_read, 0);
            if (n <= 0) break;
            buf[n] = '\0';
            full_response += buf;
            received += n;
        }

        cout << "\n--- Результат от сервера ---" << endl;
        cout << full_response << "----------------------------" << endl;
    }

    shutdown(s, SD_SEND);
    closesocket(s);
    WSACleanup();
    return 0;
}