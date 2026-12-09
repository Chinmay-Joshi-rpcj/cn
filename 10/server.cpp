#include <iostream>
#include <winsock.h>
using namespace std;

struct sockaddr_in srv;
#define PORT 9090

int main () {


    WSADATA ws;
    int nStatus= WSAStartup(MAKEWORD(2,2), &ws);
    if (nStatus < 0) {
        //ie if -1
        cout<<nStatus<<endl;
        cout<<"WSA startup failed";
        exit(EXIT_FAILURE);
    }

    int nListener= socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 
    if (nListener<0) {
        cout<<"Socket failed to open";
        exit(EXIT_FAILURE);
    }

    //bind
    srv.sin_family= AF_INET;
    srv.sin_port= htons(PORT);
    srv.sin_addr.s_addr= INADDR_ANY;
    memset(&srv.sin_zero, 0, sizeof(srv.sin_zero));
    nStatus= bind(nListener, (struct sockaddr*) &srv, sizeof(srv));
    if (nStatus<0) {
        cout<<"Bind fail";
        exit(EXIT_FAILURE);
    }

    nStatus= listen(nListener, 5);
    if (nStatus<0) {
        cout<<"Listen failed";
        exit(EXIT_FAILURE);
    }

    //accept generates a new socket id
    //this socket id is used for client comm
    int nLen= sizeof(srv);
    int nClientSocket= accept(nListener, NULL, &nLen);
    if (nClientSocket<0) {
        cout<<"Client socket not connected";
        exit(EXIT_FAILURE);
    }

    char sBuff[1024]= {0, };
    while(1) {
        nStatus= recv(nClientSocket, sBuff, 1024, 0);
        if (nStatus > 0) {
            cout<<sBuff<<endl;
        }
    }

    return 0;
}

