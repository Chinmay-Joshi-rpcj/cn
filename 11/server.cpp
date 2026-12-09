#include <iostream>
#include <winsock.h>
#include <sstream>
#include <cmath>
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

    while (1) {
        memset(sBuff, 0, sizeof(sBuff));
        nStatus= recv(nClientSocket, sBuff, 1024-1, 0);
        string reply;
        if (nStatus>0) {
            string input(sBuff);
            if (input=="exit") break;

            stringstream ss(input);
            string first;
            ss>>first;

            if (first=="sin" || first=="cos" || first=="tan") {
                double deg;;
                if (ss>>deg) {
                    double rad= deg*3.14/180;
                    double res= 0;
                    if (first=="sin") res= sin(rad);
                    else if (first=="cos") res= cos(rad);
                    else if (first=="tan") res= tan(rad);
                    cout<<"Result: "<<res<<endl;
                    reply= "Result"+ to_string(res);
                }
                else {
                    cout<<"Invalid format\n";
                }
            }
            else { //arithmetic op
                double a= stod(first);
                double b;
                char op;
                if (ss>>op>>b) {
                    if (op=='+') reply= "Result"+to_string(a+b);
                    else if (op=='-') reply= "Result"+to_string(a-b);
                    else if (op=='*') reply= "Result"+to_string(a*b);
                    else if (op=='/') reply= "Result"+to_string(a/b);
                } 
                else {
                    cout<<"Invalid format\n";
                }
            }
            send(nClientSocket, reply.c_str(), reply.length(), 0);
        }
        else {
            cout<<"Error\n";
            break;
        }
    }
    closesocket(nClientSocket);
    closesocket(nListener);
    WSACleanup();

    return 0;
}

