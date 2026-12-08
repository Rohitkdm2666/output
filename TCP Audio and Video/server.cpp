
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket, clientSocket;
    sockaddr_in serverAddr{}, clientAddr{};
    int len = sizeof(clientAddr);

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind and listen
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Waiting for sender..." << endl;

    // Accept client
    clientSocket = accept(serverSocket,
                          (sockaddr*)&clientAddr, &len);

    cout << "Sender connected!" << endl;

    // Receive file information
    char header[512] = {};

    if (!receiveAll(clientSocket, header, sizeof(header))) {
        cout << "Header receive failed!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    string info(header);
    size_t pos = info.find('|');

    if (pos == string::npos) {
        cout << "Invalid file information!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    string filename = info.substr(0, pos);
    long long fileSize = stoll(info.substr(pos + 1));

    // Extract only filename
    size_t lastSlash = filename.find_last_of("/\\");
    if (lastSlash != string::npos)
        filename = filename.substr(lastSlash + 1);

    if (filename.empty() || fileSize < 0 ||
        fileSize > 1000000000LL) {
        cout << "Invalid file details!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving: " << filename << endl;

    // Create received file
    ofstream file("received_" + filename, ios::binary);

    if (!file) {
        cout << "Cannot create output file!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[4096];
    long long received = 0;

    // Receive file data
    while (received < fileSize) {
        int amount = (int)min(4096LL, fileSize - received);

        int bytes = recv(clientSocket, buffer, amount, 0);

        if (bytes <= 0)
            break;

        file.write(buffer, bytes);
        received += bytes;
    }

    file.close();

    if (received == fileSize)
        cout << "File received successfully!" << endl;
    else
        cout << "File transfer incomplete!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
