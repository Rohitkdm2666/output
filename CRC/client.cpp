
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

// Generator polynomial
string generator = "1101";

// Convert message into binary
string toBinary(string msg) {
    string binary = "";

    for (unsigned char ch : msg) {
        for (int i = 7; i >= 0; i--) {
            binary += ((ch >> i) & 1) ? '1' : '0';
        }
    }

    return binary;
}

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

    string msg;

    cout << "Enter message: ";
    getline(cin, msg);

    if (msg.empty()) {
        cout << "Message cannot be empty!";
        WSACleanup();
        return 0;
    }

    // Convert message into binary
    string data = toBinary(msg);

    // Append three zeros
    string padded = data + "000";

    // Calculate CRC remainder
    string remainder = divideCRC(padded);

    // Generate codeword
    string codeword = data + remainder;

    cout << "\nBinary Data: " << data << endl;
    cout << "CRC Remainder: " << remainder << endl;
    cout << "Generated Codeword: " << codeword << endl;

    // Introduce error if required
    int pos;

    cout << "Enter error position (0 for no error): ";
    cin >> pos;

    if (pos < 0 || pos > (int)codeword.size()) {
        cout << "Invalid position!";
        WSACleanup();
        return 0;
    }

    if (pos != 0) {
        codeword[pos - 1] =
            (codeword[pos - 1] == '0') ? '1' : '0';
    }

    cout << "Transmitted Codeword: " << codeword << endl;

    // Create TCP socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start server first.";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    // Send codeword with newline
    string packet = codeword + "\n";

    int sent = 0;

    while (sent < (int)packet.size()) {
        int n = send(s, packet.c_str() + sent,
                     packet.size() - sent, 0);

        if (n == SOCKET_ERROR) {
            cout << "Sending failed!";
            closesocket(s);
            WSACleanup();
            return 0;
        }

        sent += n;
    }

    cout << "Data sent successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
