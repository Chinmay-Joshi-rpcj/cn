#include <iostream>
#include <winsock.h>
#include <windows.h>
#include <cstring>

using namespace std;

struct sockaddr_in srv;

DWORD WINAPI recvMsg(LPVOID lp) {
    int cs = *(int*)lp;
    char buf[1024];
    while (true) {
        memset(buf, 0, sizeof(buf));
        int s = recv(cs, buf, sizeof(buf) - 1, 0);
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

    srv.sin_family= AF_INET;
    srv.sin_port= htons(9090);
    srv.sin_addr.s_addr= INADDR_ANY;
    memset(srv.sin_zero, 0, sizeof(srv.sin_zero));

    int b= bind(n, (struct sockaddr*) &srv, sizeof(srv));
    if (b<0) {
        cout<<"bind error";
        return 1;
    }

    listen(n, 5);
    cout<<"Waiting for peer...\n";

    int len= sizeof(srv);
    int cs= accept(n, (struct sockaddr*) &srv, &len);
    if (cs<0) {
        cout<<"accept error";
        return 1;
    }

    cout<<"Peer connected\n";
    CreateThread(NULL, 0, recvMsg, &cs, 0, NULL);

    char msg[1024];
    while (true) {
        cout<<"You: ";
        cin.getline(msg, sizeof(msg));
        if (strcmp(msg, "exit")==0) break;
        send(cs, msg, strlen(msg), 0);
    }

    closesocket(cs);
    closesocket(n);
    WSACleanup();
    return 0;

}