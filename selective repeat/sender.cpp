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
    bool acked[8] = {false};

    DWORD timeout = 3000;
    setsockopt(senderSocket, SOL_SOCKET, SO_RCVTIMEO,
            (char*)&timeout, sizeof(timeout));

    while (base < totalFrames) {

        int end = min(base + windowSize, totalFrames);

        for (int i = base; i < end; i++) {
            if (!acked[i]) {
                string frame = to_string(i);

                cout << "Sending Frame: " << i << endl;

                sendto(senderSocket, frame.c_str(), frame.length(),
                    0, (sockaddr*)&receiverAddress,
                    sizeof(receiverAddress));
            }
        }

        char buffer[1024];
        sockaddr_in fromAddress;
        int fromSize = sizeof(fromAddress);

        int bytes = recvfrom(senderSocket, buffer,
                            sizeof(buffer) - 1, 0,
                            (sockaddr*)&fromAddress, &fromSize);

        if (bytes == SOCKET_ERROR) {
            cout << "Timeout! Retransmitting unacknowledged frames."
                << endl;
        }
        else {
            buffer[bytes] = '\0';
            string ack(buffer);

            int ackNo = stoi(ack.substr(3));

            if (ackNo >= base && ackNo < end) {
                acked[ackNo] = true;
                cout << "Received " << ack << endl;
            }
        }

        while (base < totalFrames && acked[base]) {
            base++;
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