#include <iostream>
#include <winsock.h>

using namespace std;

struct sockaddr_in srv;

int main () {
    WSADATA ws;
    int s= WSAStartup(MAKEWORD(2,2), &ws);
    if (s<0) {
        cout<<"Startup error";
        return 1;
    }

    int n= socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (n<0) {
        cout<<"socket error";
        return 1;
    }

    srv.sin_family= AF_INET;
    srv.sin_port= htons(9090);
    srv.sin_addr.s_addr= inet_addr("127.0.0.1");
    //192.168.56.1
    memset(srv.sin_zero, 0, sizeof(srv.sin_zero));

    char buff[1024]= {0};
    // int l= sizeof(buff);
    int srvlen= sizeof(srv);

    while (1) {
        memset(buff, 0, sizeof(buff));
        cout<<"Enter msg: ";
        cin.getline(buff, sizeof(buff));

        s= sendto(n, buff, strlen(buff), 0, (struct sockaddr*) &srv, srvlen);
        if (s<0) {
            cout<<"Client failed to send\n";
        }
        else {
            if (strcmp(buff,"exit")==0) {
                cout<<"Client exiting program\n";
                break;
            }

            char reply[1024]={0};
            s= recvfrom(n, reply, sizeof(reply)-1, 0, (struct sockaddr*) &srv, &srvlen);
            if (s<0) {
                cout<<"Client failed to receive server msg";
                break;
            }
            cout<<"Server: "<<reply<<endl;
            if (strcmp(reply, "exit")==0) {
                cout<<"Server exiting program\n";
                break;
            }
        }

    }

    closesocket(n);
    WSACleanup();

    return 0;


}