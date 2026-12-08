#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string hammingEncode(string data) {
    string code(13, '0');

    int j = 0;

    for (int i = 1; i <= 12; i++) {
        if (i != 1 && i != 2 && i != 4 && i != 8) {
            code[i] = data[j++];
        }
    }

    for (int p : {1, 2, 4, 8}) {
        int parity = 0;

        for (int i = 1; i <= 12; i++) {
            if ((i & p) && i != p)
                parity ^= (code[i] - '0');
        }

        code[p] = parity + '0';
    }

    return code.substr(1);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiverAddress;
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(5000);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    string message;

    cout << "Enter a message: ";
    getline(cin, message);

    for (char ch : message) {
        string data = "";

        for (int i = 7; i >= 0; i--)
            data += ((ch >> i) & 1) + '0';

        string codeword = hammingEncode(data);

        cout << "Original Data: " << data << endl;
        cout << "Hamming Code: " << codeword << endl;

        sendto(senderSocket, codeword.c_str(),
               codeword.length(), 0,
               (sockaddr*)&receiverAddress,
               sizeof(receiverAddress));
    }

    string endMessage = "END";

    sendto(senderSocket, endMessage.c_str(),
           endMessage.length(), 0,
           (sockaddr*)&receiverAddress,
           sizeof(receiverAddress));

    closesocket(senderSocket);
    WSACleanup();

    return 0;
}