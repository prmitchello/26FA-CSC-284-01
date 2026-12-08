// Assignment 06 - Multi-Client Chat Server

// Compile on macOS/Linux:
//   g++ -std=c++20 -Wall -Wextra -pthread ChatServer.cpp -o server

// Compile on Windows (MinGW):
//   g++ -std=c++20 -Wall -Wextra ChatServer.cpp -o server.exe -lws2_32

#include <iostream>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <algorithm>
#include <cstdlib>
#include <cstring>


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


//Function prototypes
void broadcastMessage(Socket, const std::string &);
void removeClient(Socket );
void handleClient(Socket );
bool parsePort(const char * , unsigned short & );

// Create a shared collection that stores the socket for every connected client.
// Create a mutex to protect that collection.
std::vector<Socket> clients;
std::mutex clientsMutex;


int main(int argc, char *argv[]){
        // Support these command-line forms:
        //   ./server
        //   ./server <ip>
        //   ./server <ip> <port>

        // Defaults:
        std::string ip = "127.0.0.1";
        unsigned short port = 54000;

        //Read argv values and validate the port.
        if(argc > 3){

            std::cout<<"The correct usage: ./server <ip> <port>"<<std::endl;
            return 1;
        }
        if(argc >= 2){

            ip=argv[1];
        }
        if(argc == 3){

            if(!parsePort(argv[2], port)){
                std::cout<<"invalid port"<<std::endl;
                return 1;
            }
        }

        #ifndef _WIN32
        // Prevent the program from terminating if send() targets a disconnected
        // client. Windows Winsock does not use SIGPIPE.
        std::signal(SIGPIPE, SIG_IGN);
        #endif


    #ifdef _WIN32
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0){
            std::cerr << "WSAStartup failed\n";
            return 1;
        }
    #endif

        // Create the listening socket.
        Socket Server_listenSocket = socket(AF_INET, SOCK_STREAM, 0);

        if (Server_listenSocket == INVALID_SOCKET_VALUE){

            std::cerr << "Cannot create socket\n";

            #ifdef _WIN32
                WSACleanup();
            #endif

            return 1;
        }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;


    // Set the port using htons(port).
    // Convert the IP string into serverAddr.sin_addr using inet_pton().
    serverAddr.sin_port = htons(port);

    if( inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0){

        std::cout<<"invalid IP address"<<std::endl;
        closesocket(Server_listenSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }

    //try to bind the socket, send error message if unsuccessful
    if (bind(Server_listenSocket, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr)) < 0) {

        std::cerr << "Bind failed\n";
        closesocket(Server_listenSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }

    //start listening, send error message if unsuccessful
    if (listen(Server_listenSocket, SOMAXCONN) < 0){

        std::cerr << "Listen failed\n";
        closesocket(Server_listenSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }
        std::cout << "Server listening on " << ip << ':' << port << '\n';


    // The original starter server calls accept() only once and then closes
    // the listening socket. Change this to an infinite loop.
    while (true){

        sockaddr_in clientAddr{};
        SocketLength clientSize = sizeof(clientAddr);

        // The main server thread must return to accept() so it can accept
        // another client while existing client threads continue running.
        Socket clientSocket = accept(Server_listenSocket, reinterpret_cast<sockaddr *>(&clientAddr), &clientSize);

        if (clientSocket == INVALID_SOCKET_VALUE){
            std::cerr << "Accept failed\n";
            continue;
        }

        char clientIp[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));

        // For every successful accept():
        //Display the client's IP address and port.
        std::cout << "Client connected from "<< clientIp << ':' << ntohs(clientAddr.sin_port) << '\n';

        // Add clientSocket to the shared clients vector.
        //lock clientsMutex.
        {
        std::lock_guard<std::mutex> lock(clientsMutex);
        clients.push_back(clientSocket);
        }

        //Start a new thread to handle this client.
        std::thread worker(handleClient, clientSocket);

        // Pass clientSocket to handleClient().
        // Detach or otherwise manage the thread.
        worker.detach();
    }

    // The loop above runs until the server is stopped.
    // A production server would also need an orderly server-shutdown strategy.
    closesocket(Server_listenSocket);

    #ifdef _WIN32
        WSACleanup();
    #endif

    return 0;
}

void broadcastMessage(Socket senderSocket, const std::string &message){

    std::lock_guard <std::mutex> lock(clientsMutex);

    //Loop through the connected client sockets.
    for (Socket client : clients){

        if (client == senderSocket){
            // Skip senderSocket.
            continue;
        }

        //  Send the message to every other client
        int bytesSent = send(client, message.c_str(), static_cast<int>((message.size())), 0);

        if (bytesSent < 0){
            std::cout << "message sent failure"<<std::endl;
        }
    }
}

void removeClient(Socket clientSocket){
    {
        std::lock_guard <std::mutex> lock(clientsMutex);

        // Find clientSocket in clients.
        auto it = std::find(clients.begin(), clients.end(), clientSocket);

        if (it != clients.end())
        {
            // Remove the socket from the vector.
            clients.erase(it);
        }
        else
        {
            return;
        }
    }

    // Close & clean up the socket.
    closesocket(clientSocket);
}

void handleClient(Socket clientSocket){

    char buffer[4096];

    // This function will run in a separate thread for ONE connected client.
    while (true){

        // Repeatedly call recv() on the clientSocket
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytesReceived > 0){

            std::string message(buffer, bytesReceived);

            std::cout << "client: " << message << std::endl;

            //Display the message on the server.
            broadcastMessage(clientSocket, message);
        }
        else if (bytesReceived == 0){

            std::cout<<"client disconnected"<<std::endl;
            break;

        }else{
            std::cout << "error" << std::endl;

            break;
        }
    }
    //socket removal and cleanup
    removeClient(clientSocket);
}

// Parse the optional port argument.
bool parsePort(const char *text, unsigned short &port){

    try{
        //Convert text to an integer and validate the range.
        int portID = std::stoi(text);

        if (portID > 0 && portID < 65536){

            port = static_cast<unsigned short>(portID);
            return true;
        }
    }
    catch(const std::exception& e){
        return false;
    }

    return false;
}
