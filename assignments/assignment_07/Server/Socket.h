#pragma once

/*<-------------------------------------------------------------->*/
/*<-------------------Pre-processor initiatives------------------>*/

//option to run on windows devices
#ifdef _WIN32

    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

    #include <winsock2.h>
    #include <ws2tcpip.h>
    //#pragma comment(lib, "Ws2_32.lib")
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
