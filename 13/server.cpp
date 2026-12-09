#include <iostream>
#include <winsock.h>

using namespace std;

struct sockaddr_in srv, cli;

int main () {
    WSADATA ws;
    int status= WSAStartup(MAKEWORD(2,2), &ws);
    if (status<0) {
        cout<<"Startup error\n";
        return 1;
    }

    int n= socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (n<0) {
        cout<<"Error";
        return 1;
    }

    srv.sin_family= AF_INET;
    srv.sin_port= htons(9090);
    srv.sin_addr.s_addr= INADDR_ANY;
    memset(srv.sin_zero, 0, sizeof(srv.sin_zero));

    status= bind(n, (struct sockaddr*) &srv, sizeof(srv));
    if (status<0) {
        cout<<"Error";
        return 1;
    }

    cout<<"Bind done\n";

    char buff[1024]={0};
    int l= sizeof(cli);

    while (1) {
        memset(buff, 0, sizeof(buff));
        status= recvfrom(n, buff, sizeof(buff)-1, 0, (struct sockaddr*) &cli, &l);

        if (status<0) {
            cout<<"didnt receive msg\n";
        }
        else if (status==0) {
            cout<<"client didnt send anything\n";
        }
        else {
            cout<<"Client: "<<buff<<endl;
            
            if (strcmp(buff, "exit")==0) {
                cout<<"exiting\n";
                break;
            }

            char reply[1024]= {0};
            cout<<"Server Reply: ";
            cin.getline(reply, sizeof(reply));
            status= sendto(n, reply, sizeof(reply)-1, 0, (struct sockaddr*) &cli, l);
            if (status<0) {
                cout<<"failed to send s->c\n";
            }
            if (strcmp(reply,"exit")==0) {
                cout<<"Server ending the chat\n";
                break;
            }
        }
    }

    closesocket(n);
    WSACleanup();

    return 0;
}