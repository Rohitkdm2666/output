#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiverAddress, senderAddress;

    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(5000);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(receiverSocket, (sockaddr*)&receiverAddress,
         sizeof(receiverAddress));

    char buffer[1024];

    cout << "Receiver waiting for data..." << endl;

    while (true) {
        int senderSize = sizeof(senderAddress);

        int bytes = recvfrom(receiverSocket, buffer,
                             sizeof(buffer) - 1, 0,
                             (sockaddr*)&senderAddress,
                             &senderSize);

        if (bytes == SOCKET_ERROR)
            break;

        buffer[bytes] = '\0';
        string code(buffer);

        if (code == "END")
            break;

        if (code.length() != 12)
            continue;

        int syndrome = 0;

        for (int p : {1, 2, 4, 8}) {
            int parity = 0;

            for (int i = 1; i <= 12; i++) {
                if (i & p)
                    parity ^= (code[i - 1] - '0');
            }

            if (parity)
                syndrome += p;
        }

        cout << "\nReceived Code: " << code << endl;

        if (syndrome != 0) {
            cout << "Error detected at position: "
                 << syndrome << endl;

            code[syndrome - 1] =
                (code[syndrome - 1] == '0') ? '1' : '0';

            cout << "Corrected Code: " << code << endl;
        }
        else {
            cout << "No error detected!" << endl;
        }

        string data = "";

        for (int i : {3, 5, 6, 7, 9, 10, 11, 12})
            data += code[i - 1];

        int asciiValue = stoi(data, nullptr, 2);

        cout << "Original Character: "
             << char(asciiValue) << endl;
    }

    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}