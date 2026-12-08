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
    bool received[8] = {false};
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
        string data(buffer);

        if (data == "END")
            break;

        int frameNo = stoi(data);

        cout << "\nReceived Frame: " << frameNo << endl;

        if (frameNo >= expectedFrame && frameNo < expectedFrame + 4
            && frameNo < 8) {

            received[frameNo] = true;
            cout << "Frame accepted and buffered!" << endl;

            string ack = "ACK" + to_string(frameNo);

            sendto(receiverSocket, ack.c_str(), ack.length(),
                0, (sockaddr*)&senderAddress, senderSize);

            cout << "Sent " << ack << endl;

            while (expectedFrame < 8 && received[expectedFrame]) {
                cout << "Delivered Frame: " << expectedFrame << endl;
                expectedFrame++;
            }
        }
        else if (frameNo < expectedFrame) {
            string ack = "ACK" + to_string(frameNo);

            sendto(receiverSocket, ack.c_str(), ack.length(),
                0, (sockaddr*)&senderAddress, senderSize);

            cout << "Duplicate frame. Resent " << ack << endl;
        }
    }

    cout << "Transmission completed." << endl;

    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}