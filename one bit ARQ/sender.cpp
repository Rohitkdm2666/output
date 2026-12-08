
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set timeout of 2 seconds
    DWORD timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    string message;

    cout << "Enter message: ";
    getline(cin, message);

    int seq = 0;

    // Send one character at a time
    for (int i = 0; i < (int)message.size(); i++) {

        string packet = to_string(seq) + ":" + message[i];

        bool acknowledged = false;

        while (!acknowledged) {

            cout << "\nSending Frame: " << seq
                 << " Data: " << message[i] << endl;

            sendto(s, packet.c_str(), packet.size(), 0,
                   (sockaddr*)&server, sizeof(server));

            char buffer[100];
            sockaddr_in receiver{};
            int size = sizeof(receiver);

            int len = recvfrom(s, buffer, 99, 0,
                               (sockaddr*)&receiver, &size);

            if (len == SOCKET_ERROR) {
                cout << "Timeout! Retransmitting frame...\n";
                continue;
            }

            buffer[len] = '\0';

            string ack(buffer);

            if (ack == "ACK:" + to_string(seq)) {
                cout << "Acknowledgement received: " << ack << endl;
                acknowledged = true;
            }
        }

        // Alternate sequence number
        seq = 1 - seq;
    }

    // Send END frame
    string packet = to_string(seq) + ":END";

    while (true) {
        sendto(s, packet.c_str(), packet.size(), 0,
               (sockaddr*)&server, sizeof(server));

        char buffer[100];
        sockaddr_in receiver{};
        int size = sizeof(receiver);

        int len = recvfrom(s, buffer, 99, 0,
                           (sockaddr*)&receiver, &size);

        if (len == SOCKET_ERROR) {
            cout << "Timeout! Resending END frame...\n";
            continue;
        }

        buffer[len] = '\0';

        if (string(buffer) == "ACK:" + to_string(seq))
            break;
    }

    cout << "\nAll frames sent successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
