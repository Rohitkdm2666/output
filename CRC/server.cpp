
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

string generator = "1101";

// Perform CRC division
string divideCRC(string data) {
    string temp = data;

    for (int i = 0; i <= (int)temp.size() - 4; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < 4; j++) {
                temp[i + j] =
                    (temp[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.size() - 3);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Bind socket
    if (bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed!";
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    // Listen for client
    listen(serverSocket, 1);

    cout << "Server waiting for client...\n";

    // Accept client
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Client connection failed!";
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    cout << "Client connected!\n";

    // Receive codeword
    string received = "";
    char buffer[256];
    int bytes;
    bool done = false;

    while ((bytes = recv(clientSocket, buffer, 255, 0)) > 0) {
        for (int i = 0; i < bytes; i++) {
            if (buffer[i] == '\n') {
                done = true;
                break;
            }

            received += buffer[i];
        }

        if (done)
            break;
    }

    // Check received data
    cout << "\nReceived Codeword: " << received << endl;

    bool valid = received.size() >= 4;

    for (char ch : received) {
        if (ch != '0' && ch != '1')
            valid = false;
    }

    if (!valid) {
        cout << "Invalid data received!\n";
    }
    else {
        // Check CRC
        string remainder = divideCRC(received);

        cout << "CRC Remainder: " << remainder << endl;

        if (remainder == "000")
            cout << "No error detected!\n";
        else
            cout << "Error detected!\n";
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
