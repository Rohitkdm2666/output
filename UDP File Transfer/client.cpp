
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

    SOCKET clientSocket;
    sockaddr_in serverAddr{};

    string path;

    cout << "Enter file path: ";
    getline(cin, path);

    // Open file
    ifstream file(path, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    // Get file size
    file.seekg(0, ios::end);
    long long fileSize = file.tellg();
    file.seekg(0, ios::beg);

    // Extract filename
    size_t pos = path.find_last_of("/\\");
    string filename = (pos == string::npos)
                      ? path : path.substr(pos + 1);

    if (filename.empty() || filename.size() >= 256) {
        cout << "Invalid filename!" << endl;
        file.close();
        WSACleanup();
        return 1;
    }

    // Create UDP socket
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    // Receiver address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set acknowledgement timeout
    DWORD timeout = 2000;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    // Send file information
    FileInfo info{};
    strcpy(info.filename, filename.c_str());
    info.fileSize = fileSize;

    int ack;

    bool acknowledged = false;

    for (int attempt = 0; attempt < 5; attempt++) {
        sendto(clientSocket, (char*)&info, sizeof(info), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));

        int n = recvfrom(clientSocket, (char*)&ack, sizeof(ack), 0,
                         NULL, NULL);

        if (n == sizeof(ack) && ack == -1) {
            acknowledged = true;
            break;
        }
    }

    if (!acknowledged) {
        cout << "Receiver did not respond!" << endl;
        file.close();
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    Packet packet{};
    int seq = 0;

    // Send file in packets
    while (file.read(packet.data, sizeof(packet.data)) ||
           file.gcount() > 0) {

        packet.seq = seq;
        packet.size = file.gcount();

        bool receivedAck = false;

        // Retransmit if acknowledgement is not received
        for (int attempt = 0; attempt < 5; attempt++) {

            sendto(clientSocket, (char*)&packet,
                   sizeof(int) * 2 + packet.size, 0,
                   (sockaddr*)&serverAddr, sizeof(serverAddr));

            int n = recvfrom(clientSocket, (char*)&ack, sizeof(ack),
                             0, NULL, NULL);

            if (n == sizeof(ack) && ack == seq) {
                receivedAck = true;
                break;
            }
        }

        if (!receivedAck) {
            cout << "Packet transfer failed!" << endl;
            file.close();
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        cout << "Sent packet: " << seq << endl;
        seq++;
    }

    cout << "File sent successfully!" << endl;

    file.close();
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
