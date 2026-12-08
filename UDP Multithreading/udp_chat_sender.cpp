// g++ udp_chat_sender.cpp -o sender.exe -std=c++11 -lws2_32
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

const int PORT = 5000;

SOCKET s;
sockaddr_in peer;
volatile LONG running = 1;

bool isRunning() {
    return InterlockedCompareExchange(&running, 1, 1) == 1;
}

// Receive messages
DWORD WINAPI receiveMessages(LPVOID) {
    char buffer[1024];
    int lastSeq = 0;

    while (isRunning()) {
        sockaddr_in from;
        int len = sizeof(from);

        int n = recvfrom(s, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&from, &len);

        if (n == SOCKET_ERROR) {
            if (WSAGetLastError() == WSAETIMEDOUT)
                continue;
            break;
        }

        buffer[n] = '\0';

        string msg(buffer);

        if (msg == "QUIT") {
            cout << "\nReceiver left the chat.\n";
            InterlockedExchange(&running, 0);
            break;
        }

        if (msg.find("MSG|") == 0) {
            size_t p = msg.find('|', 4);

            if (p == string::npos)
                continue;

            int seq = atoi(msg.substr(4, p - 4).c_str());
            string text = msg.substr(p + 1);

            cout << "\nReceiver [" << seq << "]: " << text << endl;
            cout << "You: ";
            cout.flush();

            if (seq > lastSeq + 1 && lastSeq != 0)
                cout << "Some messages may have been lost.\n";

            if (seq > lastSeq)
                lastSeq = seq;
        }
    }

    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    s = socket(AF_INET, SOCK_DGRAM, 0);

    if (s == INVALID_SOCKET) {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    string ip;

    cout << "Enter receiver IP: ";
    cin >> ip;
    cin.ignore();

    peer.sin_family = AF_INET;
    peer.sin_port = htons(PORT);
    peer.sin_addr.s_addr = inet_addr(ip.c_str());

    sendto(s, "HELLO", 5, 0, (sockaddr*)&peer, sizeof(peer));

    cout << "Waiting for receiver response...\n";

    DWORD handshakeTimeout = 10000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&handshakeTimeout, sizeof(handshakeTimeout));

    char buffer[1024];
    sockaddr_in from;
    int len = sizeof(from);

    int n = recvfrom(s, buffer, sizeof(buffer) - 1, 0,
                     (sockaddr*)&from, &len);

    if (n == SOCKET_ERROR) {
        cout << "Receiver not responding. Start receiver first.\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    buffer[n] = '\0';

    if (string(buffer) != "HELLO") {
        cout << "Invalid response!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver!\n";
    cout << "Type /quit to exit.\n";

    DWORD timeout = 500;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages,
                                   NULL, 0, NULL);

    if (receiver == NULL) {
        cout << "Thread creation failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int seq = 0;
    string message;

    while (isRunning()) {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (!isRunning())
            break;

        if (message == "/quit")
            break;

        seq++;

        string data = "MSG|" + to_string(seq) + "|" + message;

        sendto(s, data.c_str(), (int)data.length(), 0,
               (sockaddr*)&peer, sizeof(peer));
    }

    InterlockedExchange(&running, 0);

    sendto(s, "QUIT", 4, 0, (sockaddr*)&peer, sizeof(peer));

    WaitForSingleObject(receiver, 2000);
    CloseHandle(receiver);

    closesocket(s);
    WSACleanup();

    cout << "Sender disconnected.\n";
    return 0;
}
