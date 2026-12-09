#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

struct sockaddr_in srv;
#define PORT 9090

int main() {
    WSADATA ws;
    int nStatus = WSAStartup(MAKEWORD(2, 2), &ws);
    if (nStatus < 0) {
        exit(EXIT_FAILURE);
    }

    int nSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (nSocket < 0) {
        exit(EXIT_FAILURE);
    }

    srv.sin_family = AF_INET;
    srv.sin_port = htons(PORT);
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    memset(&srv.sin_zero, 0, sizeof(srv.sin_zero));

    nStatus = connect(nSocket, (struct sockaddr*)&srv, sizeof(srv));
    if (nStatus < 0) {
        cout << "Connect failed" << endl;
        exit(EXIT_FAILURE);
    }

    // Place a small sample .mp3 (for 12a) or .mp4 (for 12b) in the same folder
    ifstream inFile("sample.mp3", ios::binary);
    if (!inFile) {
        cout << "Could not open source file! Check filename." << endl;
        closesocket(nSocket);
        WSACleanup();
        return 1;
    }

    char buff[1024];
    long totalBytes = 0;

    while (!inFile.eof()) {
        inFile.read(buff, sizeof(buff));
        int bytesRead = inFile.gcount(); // Exact number of bytes read in this chunk

        if (bytesRead > 0) {
            send(nSocket, buff, bytesRead, 0);
            totalBytes += bytesRead;
        }
    }

    cout << "[Client] File sent successfully! Total sent: " << totalBytes << " bytes." << endl;

    inFile.close();
    closesocket(nSocket); // Closing socket signals EOF (recv == 0) to the server
    WSACleanup();

    return 0;
}