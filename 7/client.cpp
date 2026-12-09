#include <iostream>
#include <winsock.h>
#include <cstring>

using namespace std;

#define swl 3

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

    int frames[]= {0,1,2,3,4,5,6,7,8};
    int N=9;
    int acked[9]= {0};
    int sent[9]= {0};
    int i= 0, j=swl-1;

    while (i<N) {
        //sending part
        int s;
        for (int k=i; k<=j && k<N; k++) {
            if (sent[k]==0 && acked[k]==0) {
                int f= frames[k];
                s= send(n, (const char*) &f, sizeof(f), 0);
                cout<<"Sent "<<f<<endl;
                if (s<0) {
                    cout<<"didnt send stuff\n";
                }
                sent[k]= 1;
                Sleep(100);
            }
        }

        //receiving part
        fd_set fr;
        FD_ZERO(&fr);
        FD_SET(n, &fr);
        struct timeval tv;
        tv.tv_sec=2;
        tv.tv_usec=0;

        int r= select(0, &fr, NULL, NULL, &tv);
        if (r==0) {
            cout<<"Timeout occurred\n";
            for (int k=i; k<=j && k<N; k++) {
                if (acked[k]==0) {
                    int f= frames[k];
                    s= send(n, (const char*) &f, sizeof(f), 0);
                    cout<<"Resent "<<f<<endl;
                    Sleep(100);
                }
            }
        }
        else {
            int ack= -99;
            s= recv(n, (char*) &ack, sizeof(ack), 0);
            if (s<=0) break;

            if (ack>=0) {
                cout<<"Received ack- "<<ack<<endl;
                acked[ack]= 1;
                while (i<N && acked[i]==1) {
                    i++;
                    j++;
                }
            }
            else {
                int nak= -ack;
                cout<<"Received NAK- "<<nak<<endl;
                int f= frames[nak];
                s= send(n, (const char*) &f, sizeof(f), 0);
                cout<<"Resent selectively- "<<f<<endl;
                Sleep(100);
            }
        }
    }

    closesocket(n);
    WSACleanup();
    return 0;

}