#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET receiverSocket;
    sockaddr_in receiverAddress, senderAddress;

    receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(5000);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(receiverSocket, (sockaddr*)&receiverAddress,
        sizeof(receiverAddress));

    int expectedFrame = 0;
    char buffer[1024];

    cout << "Receiver waiting for frames..." << endl;

    while (true) {
        int senderSize = sizeof(senderAddress);

        int bytes = recvfrom(receiverSocket, buffer,
                            sizeof(buffer) - 1, 0,
                            (sockaddr*)&senderAddress,
                            &senderSize);

        if (bytes == SOCKET_ERROR)
            break;

        buffer[bytes] = '\0';
        string received(buffer);

        if (received == "END")
            break;

        int frameNo = stoi(received);

        cout << "Received Frame: " << frameNo << endl;

        if (frameNo == expectedFrame) {
            cout << "Frame accepted!" << endl;
            expectedFrame++;

        } else {
            cout << "Out-of-order frame discarded!" << endl;
        }

        string ack = "ACK" + to_string(expectedFrame);

        sendto(receiverSocket, ack.c_str(), ack.length(),
            0, (sockaddr*)&senderAddress, senderSize);

        cout << "Sent " << ack << endl;
    }

    cout << "Transmission completed." << endl;

    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}