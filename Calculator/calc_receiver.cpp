
#include <iostream>
#include <winsock2.h>
#include <cmath>
#include <sstream>
#include <iomanip>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// Send complete message
void sendLine(SOCKET s, string msg) {
    msg += "\n";
    send(s, msg.c_str(), msg.size(), 0);
}

// Receive one complete message
string recvLine(SOCKET s) {
    string msg;
    char ch;

    while (recv(s, &ch, 1, 0) > 0) {
        if (ch == '\n')
            break;
        msg += ch;
    }

    return msg;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket, clientSocket;
    sockaddr_in serverAddr{}, clientAddr{};
    int size = sizeof(clientAddr);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &size);
    cout << "Client connected!" << endl;

    string msg;

    while (true) {
        msg = recvLine(clientSocket);

        if (msg.empty())
            break;

        stringstream ss(msg);

        int choice;
        double a, b = 0, result = 0;

        ss >> choice;

        if (choice == 0)
            break;

        ss >> a;

        if (choice >= 1 && choice <= 4)
            ss >> b;

        switch (choice) {
            case 1:
                result = a + b;
                break;

            case 2:
                result = a - b;
                break;

            case 3:
                result = a * b;
                break;

            case 4:
                if (b == 0) {
                    sendLine(clientSocket, "Division by zero!");
                    continue;
                }
                result = a / b;
                break;

            case 5:
                result = sin(a * 3.14159265 / 180);
                break;

            case 6:
                result = cos(a * 3.14159265 / 180);
                break;

            case 7:
                if (fabs(cos(a * 3.14159265 / 180)) < 1e-10) {
                    sendLine(clientSocket, "Tan is undefined!");
                    continue;
                }
                result = tan(a * 3.14159265 / 180);
                break;

            default:
                sendLine(clientSocket, "Invalid choice!");
                continue;
        }

        stringstream output;
        output << fixed << setprecision(4) << result;

        sendLine(clientSocket, output.str());

        cout << "Result sent: " << output.str() << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
