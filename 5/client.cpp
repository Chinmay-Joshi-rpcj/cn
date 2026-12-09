#include <iostream>
#include <winsock.h>
#include <cstring>

using namespace std;

struct sockaddr_in cli;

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

    char buff[1024]= {0};
    while (1) {
        memset(buff, 0, sizeof(buff));
        cout<<"Enter message: ";
        cin.getline(buff, sizeof(buff)-1);

        while (1) {

            int s= send(n, buff, strlen(buff), 0);
            if (s<0) {
                cout<<"Error sending message\n";
            }

            if (strcmp(buff,"exit")==0) {
                break;
            }

            fd_set fr;
            FD_ZERO (&fr);
            FD_SET(n, &fr);

            struct timeval tv;
            tv.tv_sec= 2;
            tv.tv_usec= 0;

            int r= select(0, &fr, NULL, NULL, &tv);
            if (r==0) {
                cout<<"Timeout occurred, resending\n";
                continue;
            }
            else if (r<0) {
                cout<<"select error";
                break;
            }
            else {
                break;
            }
        }


        char ack[1024]= {0};
        s= recv(n, ack, sizeof(ack)-1, 0);
        if (s<0) {
            cout<<"Error receiving message\n";
        }
        else {
            cout<<ack<<endl;
        }
        if (strcmp(buff, "exit")==0) {
            cout<<"Exiting the program\n";
            break;
        }
    }

    closesocket(n);
    WSACleanup();
    return 0;
    
}