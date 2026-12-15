#pragma once


#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <algorithm>
#include <cstring>

//#include "User.h"

using namespace std;

/*<-------------------------------------------------------------->*/
/*<-------------------Pre-processor initiatives------------------>*/

//option to run on windows devices
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "Ws2_32.lib")
    using Socket = SOCKET;
    using SocketLength = int;
    constexpr Socket INVALID_SOCKET_VALUE = INVALID_SOCKET;
#else
    //else include packages for macOS/linux systems
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <csignal>
    using Socket = int;
    using SocketLength = socklen_t;
    constexpr Socket INVALID_SOCKET_VALUE = -1;
#define closesocket close
#endif

/*<-------------------------------------------------------------->*/


class Server{

    private:
        Socket serverSocket;
        std::vector<Socket> clients;
        std::mutex clientsMutex;

    public:

        Server(int argc, char* argv[]);


        void broadcastMessage(Socket senderSocket, const std::string &message);

        bool initialize(int argc, char* argv[]);

        void acceptClients();

        void removeClient(Socket clientSocket);

        void handleClient(Socket clientSocket);

        bool parsePort(const char *text, unsigned short &port);

};
