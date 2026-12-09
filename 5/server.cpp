#include <iostream>
#include <winsock.h>
#include <cstring>
#include <cstdlib>

using namespace std;

struct sockaddr_in srv, cli; 

int main () {
    WSADATA ws;
    int s= WSAStartup(MAKEWORD(2,2), &ws);
    if (s!=0) {
        cout<<"startup error";
        return 1;
    }

    int n= socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (n<0) {
        cout<<"Socket not created error";
        return 1;
    }

    srv.sin_family= AF_INET;
    srv.sin_port= htons(9090);
    srv.sin_addr.s_addr= INADDR_ANY;
    memset(srv.sin_zero, 0, sizeof(srv.sin_zero));

    s= bind(n, (struct sockaddr*) &srv, sizeof(srv));
    if (s<0) {
        cout<<"Bind error";
        return 1;
    }

    s= listen(n, 5);
    if (s<0) {
        cout<<"listen error";
        return 1;
    }

    int l= sizeof(cli);
    int c= accept(n, (struct sockaddr*) &cli, &l);
    if (c<0) {
        cout<<"accept error";
        return 1;
    }

    cout<<"Connection established\n";

    char buff[1024]= {0};
    int b= sizeof(buff);
    while (1) {
        memset(buff, 0, sizeof(buff));
        s= recv(c, buff, b-1, 0);
        if (s<1) {
            cout<<"S: error in receiving code\n";
        }
        else {
            cout<<"C: "<<buff<<endl;
            
            int r= rand()%10;
            if (r<8) {
                char reply[1024]= {0};
                strcpy(reply, "S: Acknowledged\n");
                s= send(c, reply, strlen(reply), 0);
                if (s<0) {
                    cout<<"S: error sending acknowledgement\n";
                }
            }
            else {
                cout<<"Ack got lost\n";
            }

            if (strcmp(buff,"exit")==0) {
                cout<<"Exiting the program\n";
                break;
            }
        }
        
    }
    closesocket(n);
    closesocket(c);
    WSACleanup();

    return 0;
    
}