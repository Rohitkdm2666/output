
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void sendLine(SOCKET s, string msg) {
    msg += "\n";
    send(s, msg.c_str(), msg.size(), 0);
}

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

    SOCKET clientSocket;
    sockaddr_in serverAddr{};

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    int choice;
    double a, b;
    string msg;

    while (true) {
        cout << "\n===== CALCULATOR =====\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Sine\n";
        cout << "6. Cosine\n";
        cout << "7. Tangent\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            sendLine(clientSocket, "0");
            break;
        }

        if (choice < 1 || choice > 7) {
            cout << "Invalid choice!\n";
            continue;
        }

        cout << "Enter first number/angle: ";
        cin >> a;

        msg = to_string(choice) + " " + to_string(a);

        if (choice >= 1 && choice <= 4) {
            cout << "Enter second number: ";
            cin >> b;
            msg += " " + to_string(b);
        }

        sendLine(clientSocket, msg);

        string result = recvLine(clientSocket);

        cout << "Result: " << result << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
