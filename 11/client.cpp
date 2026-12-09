#include <iostream>
#include <winsock.h>
using namespace std;

struct sockaddr_in srv;

int main () {
    WSADATA ws;
    WSAStartup(MAKEWORD(2,2), &ws);

    int nListener= socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    
    srv.sin_family= AF_INET;
    srv.sin_port= htons(9090);
    srv.sin_addr.s_addr= inet_addr("127.0.0.1");
    memset(srv.sin_zero, 0, sizeof(srv.sin_zero));

    int nStatus= connect(nListener, (struct sockaddr*) &srv, sizeof(srv));

    while (1) {
        char buff[200];
        cout<<"Enter op: ";
        memset(buff, 0, sizeof(buff));
        cin.getline(buff, sizeof(buff));
        int status= send(nListener, buff, strlen(buff), 0);
        if (string(buff)=="exit") {
            break;
        }
        char reply[200]= {0};
        int nrecv= recv(nListener, reply, sizeof(reply)-1, 0);
        if (nrecv>0) {
            cout<<reply<<endl;
        }
    }
    cout<<"PRogram done\n";
    closesocket(nListener);
    WSACleanup();


    return 0;


}