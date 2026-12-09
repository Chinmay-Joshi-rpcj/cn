#include <iostream>
#include <winsock.h>
using namespace std;

struct sockaddr_in srv;
#define PORT 9090

int main () {

    WSADATA ws;
    int nStatus= WSAStartup(MAKEWORD(2,2), &ws);
    if (nStatus<0) {
        exit(EXIT_FAILURE);
    }

    int nSocket= socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (nSocket<0) {
        exit(EXIT_FAILURE);
    }

    srv.sin_family= AF_INET;
    srv.sin_port= htons(PORT);
    srv.sin_addr.s_addr= inet_addr("192.168.56.1");
    memset(&srv.sin_zero, 0, sizeof(srv.sin_zero));

    nStatus= connect(nSocket, (struct sockaddr*) &srv, sizeof(srv));
    if (nStatus<0) {
        exit(EXIT_FAILURE);
    }

    while (1) {
        char sBuff[200];
        cout<<"Enter message: ";
        // cin>>sBuff;
        cin.getline(sBuff, sizeof(sBuff));

        nStatus= send(nSocket, sBuff, strlen(sBuff), 0);

        if (nStatus<0) {
            cout<<"send fail";
            exit(EXIT_FAILURE);
        }
        else if (nStatus>0) { //nstatus takes value of no of bits sent, not 0
            cout<<"msg sent"<<endl;
        }
    }




    






    return 0;
}