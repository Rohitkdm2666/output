// g++ chat_receiver.cpp -o receiver.exe -lws2_32
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

SOCKET clientSocket;
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID lpParam) {
    char buffer[1024];
    int bytesReceived;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytesReceived <= 0)
            break;

        buffer[bytesReceived] = '\0';

        cout << "\nClient: " << buffer;
        cout << "\nYou: ";
    }

    InterlockedExchange(&running, 0);
    return 0;
}

int main() {
    WSADATA wsa;
    SOCKET serverSocket;
    sockaddr_in server;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    listen(serverSocket, 1);

    cout << "Waiting for client...\n";

    clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected!\n";

    HANDLE receiver = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        cout << "You: ";
        getline(cin, message);

        if (message == "/quit") {
            send(clientSocket, "User disconnected", 18, 0);
            break;
        }

        message += "\n";
        send(clientSocket, message.c_str(), message.length(), 0);
    }

    InterlockedExchange(&running, 0);
    shutdown(clientSocket, SD_BOTH);

    WaitForSingleObject(receiver, INFINITE);

    CloseHandle(receiver);
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
