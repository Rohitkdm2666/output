
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <cstring>

using namespace std;

// Remove http://, https:// and any path from the URL
string getHostname(string url) {
    size_t pos = url.find("://");

    if (pos != string::npos) {
        url = url.substr(pos + 3);
    }

    pos = url.find('/');
    if (pos != string::npos) {
        url = url.substr(0, pos);
    }

    pos = url.find(':');
    if (pos != string::npos) {
        url = url.substr(0, pos);
    }

    return url;
}

// Forward DNS lookup: URL to IP
void forwardLookup(string url) {
    string hostname = getHostname(url);

    hostent *host = gethostbyname(hostname.c_str());

    if (host == NULL) {
        cout << "Unable to find IP address.\n";
        return;
    }

    struct in_addr address;
    memcpy(&address, host->h_addr_list[0], sizeof(address));

    cout << "Hostname: " << hostname << endl;
    cout << "IP Address: " << inet_ntoa(address) << endl;
}

// Reverse DNS lookup: IP to hostname
void reverseLookup(string ip) {
    struct in_addr address;

    address.s_addr = inet_addr(ip.c_str());

    if (address.s_addr == INADDR_NONE) {
        cout << "Invalid IP address.\n";
        return;
    }

    hostent *host = gethostbyaddr(
        (const char *)&address,
        sizeof(address),
        AF_INET
    );

    if (host == NULL) {
        cout << "Hostname not found for this IP.\n";
        return;
    }

    cout << "IP Address: " << ip << endl;
    cout << "Hostname: " << host->h_name << endl;
}

int main() {
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    int choice;
    string input;

    cout << "===== DNS LOOKUP =====\n";
    cout << "1. URL to IP Address\n";
    cout << "2. IP Address to URL\n";

    cout << "Enter your choice: ";
    cin >> choice;

    cin.ignore(10000, '\n');

    if (choice == 1) {
        cout << "Enter URL: ";
        getline(cin, input);

        forwardLookup(input);
    }
    else if (choice == 2) {
        cout << "Enter IP Address: ";
        getline(cin, input);

        reverseLookup(input);
    }
    else {
        cout << "Invalid choice.\n";
    }

    WSACleanup();

    return 0;
}
