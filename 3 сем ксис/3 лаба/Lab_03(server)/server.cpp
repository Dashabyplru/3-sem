#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

struct Book {
    int regNumber;
    char author[50];
    char title[100];
    int year;
    char publisher[50];
    int pages;
};

const int BOOK_COUNT = 5;
Book library[BOOK_COUNT] = {
    {1, "Лукашенко", "Основы программирования на C++", 2020, "БГТУ", 350},
    {2, "Лукашенко", "Компьютерные сети и TCP/IP", 2022, "БГТУ", 420},
    {3, "Толстой", "Война и мир", 1869, "Русская классика", 1225},
    {4, "Достоевский", "Преступление и наказание", 1866, "Русская классика", 672},
    {5, "Лукашенко", "Алгоритмы и структуры данных", 2023, "БГТУ", 510}
};

DWORD WINAPI ThreadFunc(LPVOID param) {
    SOCKET s2 = *(SOCKET*)param;
    delete (SOCKET*)param;

    char query[256] = { 0 };
    int n;

    while ((n = recv(s2, query, sizeof(query) - 1, 0)) > 0) {
        query[n] = '\0';
        query[strcspn(query, "\r\n")] = 0;

        string result = "";

        for (int i = 0; i < BOOK_COUNT; ++i) {
            if (strstr(library[i].author, query) != nullptr) {
                result += to_string(library[i].regNumber) + " | " +
                    library[i].author + " | " +
                    library[i].title + " | " +
                    to_string(library[i].year) + " | " +
                    library[i].publisher + " | " +
                    to_string(library[i].pages) + " стр.\n";
            }
        }

        if (result.empty()) {
            result = "Книги данного автора не найдены.\n";
        }

        int len = result.length();
        int netlen = htonl(len);
        send(s2, (char*)&netlen, sizeof(netlen), 0);
        send(s2, result.c_str(), len, 0);

        memset(query, 0, sizeof(query));
    }

    cout << "Клиент отключился, соединение закрыто." << endl;
    closesocket(s2);
    return 0;
}

int main() {
    setlocale(LC_ALL, "Russian");
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "Ошибка инициализации Winsock" << endl;
        return 1;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) {
        cout << "Ошибка создания сокета: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(1280);
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
        cout << "Ошибка bind: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "Ошибка listen: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    cout << "Сервер запущен и ожидает подключения на порту 1280..." << endl;

    while (true) {
        sockaddr_in client_addr;
        int client_addr_size = sizeof(client_addr);
        SOCKET client_socket = accept(s, (sockaddr*)&client_addr, &client_addr_size);

        if (client_socket == INVALID_SOCKET) {
            cout << "Ошибка accept: " << WSAGetLastError() << endl;
            break;
        }

        cout << "Подключился клиент. Создаем поток..." << endl;

        SOCKET* arg = new SOCKET(client_socket);
        HANDLE h = CreateThread(NULL, 0, ThreadFunc, arg, 0, NULL);

        if (h) {
            CloseHandle(h);
        }
        else {
            cout << "Ошибка создания потока: " << GetLastError() << endl;
            closesocket(client_socket);
            delete arg;
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}