
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

struct FileInfo {
    char filename[256];
    long long fileSize;
};

struct Packet {
    int seq;
    int size;
    char data[1024];
};

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    sockaddr_in serverAddr{}, senderAddr{};
    int addrLen = sizeof(senderAddr);

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    // Server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Waiting for sender..." << endl;

    // Receive file information
    FileInfo info{};

    int n = recvfrom(serverSocket, (char*)&info, sizeof(info), 0,
                     (sockaddr*)&senderAddr, &addrLen);

    if (n != sizeof(info) || info.fileSize < 0 ||
        info.fileSize > 1000000000LL) {
        cout << "Invalid file information!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    info.filename[255] = '\0';

    string filename = info.filename;

    // Extract only filename
    size_t pos = filename.find_last_of("/\\");
    if (pos != string::npos)
        filename = filename.substr(pos + 1);

    if (filename.empty()) {
        cout << "Invalid filename!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving: " << filename << endl;

    ofstream file("received_" + filename, ios::binary);

    if (!file) {
        cout << "Cannot create file!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Acknowledge file information
    int ack = -1;

    sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
           (sockaddr*)&senderAddr, addrLen);

    Packet packet{};
    long long received = 0;
    int expectedSeq = 0;

    // Receive file packets
    while (received < info.fileSize) {

        n = recvfrom(serverSocket, (char*)&packet,
                     sizeof(packet), 0,
                     (sockaddr*)&senderAddr, &addrLen);

        if (n < (int)(sizeof(int) * 2))
            continue;

        if (packet.size < 0 || packet.size > 1024)
            continue;

        if (n != (int)(sizeof(int) * 2 + packet.size))
            continue;

        // Accept only the expected packet
        if (packet.seq == expectedSeq &&
            packet.size <= info.fileSize - received) {

            file.write(packet.data, packet.size);

            received += packet.size;
            expectedSeq++;

            cout << "Received packet: " << packet.seq << endl;
        }

        // Acknowledge the received packet
        if (packet.seq == expectedSeq - 1) {
            ack = packet.seq;

            sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&senderAddr, addrLen);
        }
    }

    file.close();

    cout << "File received successfully!" << endl;
    cout << "Saved as: received_" << filename << endl;

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
