#include <iostream>
#include <winsock.h>
#include <cstring>

using namespace std;

#define swl 3

struct sockaddr_in srv;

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
    cout<<"Waiting for client...\n";

    int len= sizeof(srv);
    int cs= accept(n, (struct sockaddr*) &srv, &len);
    if (cs<0) {
        cout<<"accept error";
        return 1;
    }

    cout<<"Client connected\n";

    int N=9;
    int received[9]= {0};
    int expected= 0;
    int drop_once= 1;

    while (expected<N) {
        int f= -1;
        s= recv(cs, (char*) &f, sizeof(f), 0);
        if (s<=0) break;

        //simulate loss of frame 1 once to show selective repeat
        if (f==1 && drop_once==1) {
            cout<<"Simulated loss of frame "<<f<<endl;
            drop_once= 0;
            continue;
        }

        if (f>=expected && f<expected+swl) {
            received[f]= 1;
            cout<<"Received frame "<<f<<endl;

            //send individual ACK for received frame
            int ack= f;
            send(cs, (const char*) &ack, sizeof(ack), 0);
            cout<<"Sent ack- "<<ack<<endl;

            //if out-of-order frame arrived, send NAK for missing expected frame
            if (f>expected) {
                Sleep(100);
                int nak= -expected;
                send(cs, (const char*) &nak, sizeof(nak), 0);
                cout<<"Sent NAK- "<<expected<<endl;
            }

            //slide receiver window for in-order buffered frames
            while (expected<N && received[expected]==1) {
                cout<<"Delivered frame "<<expected<<endl;
                expected++;
            }
        }
    }

    closesocket(cs);
    closesocket(n);
    WSACleanup();
    return 0;

}