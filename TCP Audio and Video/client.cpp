
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool sendAll(SOCKET s, const char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    sockaddr_in serverAddr{};

    string path;

    cout << "Enter audio/video file path: ";
    getline(cin, path);

    // Open file
    ifstream file(path, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    // Get file size
    file.seekg(0, ios::end);
    long long fileSize = file.tellg();
    file.seekg(0, ios::beg);

    // Extract filename
    size_t lastSlash = path.find_last_of("/\\");
    string filename = (lastSlash == string::npos)
                      ? path : path.substr(lastSlash + 1);

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send filename and file size
    string info = filename + "|" + to_string(fileSize);

    char header[512] = {};

    if (info.size() >= sizeof(header)) {
        cout << "Filename is too long!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    copy(info.begin(), info.end(), header);

    if (!sendAll(clientSocket, header, sizeof(header))) {
        cout << "Header sending failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[4096];

    // Send file data in chunks
    while (file.read(buffer, sizeof(buffer)) ||
           file.gcount() > 0) {

        int bytes = file.gcount();

        if (!sendAll(clientSocket, buffer, bytes)) {
            cout << "File sending failed!" << endl;
            file.close();
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }
    }

    cout << "File sent successfully!" << endl;

    file.close();

    // Finish sending
    shutdown(clientSocket, SD_SEND);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
