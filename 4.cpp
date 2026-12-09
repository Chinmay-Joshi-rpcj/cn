#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024

// Modulo-2 XOR division to compute CRC remainder
string computeCRC(string dividend, string divisor) {
    int g = divisor.length();
    for (int i = 0; i <= (int)dividend.length() - g; i++) {
        if (dividend[i] == '1') {
            for (int j = 0; j < g; j++) {
                dividend[i + j] = (dividend[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }
    return dividend.substr(dividend.length() - (g - 1));
}

int main() {
    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // 1. Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed: " << WSAGetLastError() << endl;
        return -1;
    }

    // 2. Create UDP Socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == INVALID_SOCKET) {
        cout << "Socket creation failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return -1;
    }

    // 3. Configure Peer/Server Address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change to Peer IP on LAN/Wi-Fi

    // 4. Input Dataword and Generator
    string data, divisor;
    cout << "Enter Dataword (binary): ";
    cin >> data;
    cout << "Enter Divisor / Generator (binary, e.g., 1101): ";
    cin >> divisor;

    // 5. Append (g - 1) zeros and compute CRC
    int g = divisor.length();
    string padded_data = data + string(g - 1, '0');
    string crc = computeCRC(padded_data, divisor);
    string codeword = data + crc;

    cout << "Appended Dataword : " << padded_data << endl;
    cout << "CRC Remainder     : " << crc << endl;
    cout << "Transmitted Frame : " << codeword << endl;

    // 6. Optional Single-Bit Error Injection for Demo
    char choice;
    cout << "Do you want to inject a single-bit error? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        int pos;
        cout << "Enter bit index to flip (0 to " << codeword.length() - 1 << "): ";
        cin >> pos;
        if (pos >= 0 && pos < (int)codeword.length()) {
            codeword[pos] = (codeword[pos] == '0') ? '1' : '0';
            cout << "Corrupted Frame   : " << codeword << endl;
        }
    }

    // 7. Send Divisor and Codeword to Peer via UDP
    string packet = divisor + ":" + codeword;
    sendto(sockfd, packet.c_str(), (int)packet.length(), 0,
           (struct sockaddr *)&server_addr, sizeof(server_addr));
    cout << "Packet sent to peer!" << endl;

    // 8. Receive Acknowledgement / Status from Peer
    int len = sizeof(server_addr);
    memset(buffer, 0, BUFFER_SIZE);
    int n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                     (struct sockaddr *)&server_addr, &len);
    if (n > 0) {
        buffer[n] = '\0';
        cout << "Peer Response     : " << buffer << endl;
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}