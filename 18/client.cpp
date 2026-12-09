#include <iostream>
#include <winsock.h>
#include <windows.h>
#include <cstring>

using namespace std;

struct sockaddr_in cli;

DWORD WINAPI recvMsg(LPVOID lp) {
    int n = *(int*)lp;
    char buf[1024];
    while (true) {
        memset(buf, 0, sizeof(buf));
        int s = recv(n, buf, sizeof(buf) - 1, 0);
        if (s <= 0) break;
        cout << "\nPeer: " << buf << "\nYou: ";
    }
    return 0;
}

int main () {

    WSADATA ws;
    int s= WSAStartup(MAKEWORD(2,2), &ws);
    if (s<0) {
        cout<<"startup error";
        return 1;
    }

    int n= socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (n<0) {
        cout<<"socket creation error";
        return 1;
    }

    cli.sin_family= AF_INET;
    cli.sin_port= htons(9090);
    cli.sin_addr.s_addr= inet_addr("127.0.0.1");
    memset(cli.sin_zero, 0, sizeof(cli.sin_zero));

    int st= connect(n, (struct sockaddr*) &cli, sizeof(cli));
    if (st<0) {
        cout<<"client connection error";
        return 1;
    }

    cout<<"Connection established\n";
    CreateThread(NULL, 0, recvMsg, &n, 0, NULL);

    char msg[1024];
    while (true) {
        cout<<"You: ";
        cin.getline(msg, sizeof(msg));
        if (strcmp(msg, "exit")==0) break;
        send(n, msg, strlen(msg), 0);
    }

    closesocket(n);
    WSACleanup();
    return 0;

}