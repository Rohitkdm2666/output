#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiverAddress;
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(5000);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    int windowSize = 4;
    int totalFrames = 8;
    int base = 0;
    int nextFrame = 0;

    DWORD timeout = 3000;
    setsockopt(senderSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    while (base < totalFrames) {

        while (nextFrame < base + windowSize &&
               nextFrame < totalFrames) {

            string frame = to_string(nextFrame);

            cout << "Sending Frame: " << nextFrame << endl;

            sendto(senderSocket, frame.c_str(), frame.length(),
                   0, (sockaddr*)&receiverAddress,
                   sizeof(receiverAddress));

            nextFrame++;
        }

        char buffer[1024];
        sockaddr_in fromAddress;
        int fromSize = sizeof(fromAddress);

        int bytes = recvfrom(senderSocket, buffer,
                             sizeof(buffer) - 1, 0,
                             (sockaddr*)&fromAddress, &fromSize);

        if (bytes == SOCKET_ERROR) {
            cout << "Timeout! Retransmitting from Frame "
                 << base << endl;

            nextFrame = base;
        }
        else {
            buffer[bytes] = '\0';
            string ack(buffer);

            int ackNo = stoi(ack.substr(3));

            cout << "Received " << ack << endl;

            if (ackNo > base && ackNo <= nextFrame)
                base = ackNo;
        }
    }

    string endMessage = "END";

    sendto(senderSocket, endMessage.c_str(), endMessage.length(),
           0, (sockaddr*)&receiverAddress,
           sizeof(receiverAddress));

    cout << "All frames transmitted successfully!" << endl;

    closesocket(senderSocket);
    WSACleanup();

    return 0;
}