
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "Server waiting for frames...\n";

    int expected = 0;
    char buffer[100];

    while (true) {

        int size = sizeof(client);

        int len = recvfrom(s, buffer, 99, 0,
                           (sockaddr*)&client, &size);

        if (len == SOCKET_ERROR)
            continue;

        buffer[len] = '\0';

        string packet(buffer);

        if (packet.size() < 3 || packet[1] != ':') {
            cout << "Invalid frame received!\n";
            continue;
        }

        int seq = packet[0] - '0';
        string data = packet.substr(2);

        if (seq != 0 && seq != 1) {
            cout << "Invalid sequence number!\n";
            continue;
        }

        // Check expected sequence number
        if (seq == expected) {

            if (data == "END") {
                cout << "Communication ended.\n";
            }
            else {
                cout << "Received Frame " << seq
                     << " Data: " << data << endl;
            }

            expected = 1 - expected;
        }
        else {
            cout << "Duplicate frame received: "
                 << seq << endl;
        }

        // Send acknowledgement
        string ack = "ACK:" + to_string(seq);

        sendto(s, ack.c_str(), ack.size(), 0,
               (sockaddr*)&client, size);

        cout << "Sent " << ack << endl;

        if (data == "END" && seq != expected)
            break;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
