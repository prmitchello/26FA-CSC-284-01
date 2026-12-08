// Assignment 06 - Multithreaded Chat Client
//
// Compile on macOS/Linux:
//   g++ -std=c++20 -Wall -Wextra -pthread ChatClient.cpp -o client
//
// Compile on Windows (MinGW):
//   g++ -std=c++20 -Wall -Wextra ChatClient.cpp -o client.exe -lws2_32

#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdlib>
#include <cstring>


/*<-------------------------------------------------------------->*/
/*<------------------Pre-processor initiatives------------------->*/

//option to run on windows devices
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "Ws2_32.lib")
    using Socket = SOCKET;
    constexpr Socket INVALID_SOCKET_VALUE = INVALID_SOCKET;
#else
//else include packages for mac/linux systems
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    using Socket = int;
    constexpr Socket INVALID_SOCKET_VALUE = -1;
    #define closesocket close
#endif
/*<-------------------------------------------------------------->*/


//Function prototypes
void receiveMessages(Socket clientSocket);
bool parsePort(const char* text, unsigned short& port);


// Create shared connection state so the main thread can tell whether the
// receiving thread has detected a disconnection.
std::atomic<bool> connected{true};

//a mutex to keep output from the two threads from interleaving.
std::mutex outputMutex;



int main(int argc, char* argv[]){

    // Support these command-line forms:
    //   ./client
    //   ./client <ip>
    //   ./client <ip> <port>

    // Defaults:
    std::string ip = "127.0.0.1";
    unsigned short port = 54000;



    // Read argv values and validate the port.
    if(argc > 3){

        std::cout<<"the correct usage is ./client <ip> <port>"<<std::endl;
        return 1;

    }
    if(argc >= 2){

        ip = argv[1];

    }
    if(argc == 3){
        if(!parsePort(argv[2], port)){

            std::cout<<"invalid port"<<std::endl;
            return 1;
        }
    }


    #ifdef _WIN32
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0){
            std::cerr << "WSAStartup failed\n";
            return 1;
        }
    #endif


    Socket clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET_VALUE){

        std::cerr << "Failed to create socket\n";

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;

    // Set the port and convert the IP address.
    serverAddr.sin_port = htons(port);
    if( inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0){

        std::cout<<"invalid IP address"<<std::endl;
        closesocket(clientSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }

    //try and connect the client socket to the server
    if (connect(clientSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {

        std::cerr << "Connection failed\n";
        closesocket(clientSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return 1;
    }

    std::cout << "Connected to " << ip << ':' << port << '\n';
    std::cout << "Type messages. Enter 'quit' to exit.\n";


    // Start a receiving thread AFTER the connection succeeds.
    std::thread receiver(receiveMessages, clientSocket);



    //the main thread is responsible for collect user input and send it as a message
    std::string input;

    while (connected){

        std::cout << "> ";

        // Exit if the user enters "quit" or input ends.
        if (!std::getline(std::cin, input))
            break;

        if (input == "quit")
            break;


        // Send input to the server.
        int bytesSent = send(clientSocket, input.c_str(), static_cast<int>(input.size()), 0);


        // Check the return value of send().
        if(bytesSent < 0){

            std::cout<<"error sending message"<<std::endl;
            break;
        }


    }

    connected = false;

    // Shut down the connection so a receiver blocked in recv() can wake up.

    #ifdef _WIN32
        //Windows:
        shutdown(clientSocket, SD_BOTH);

    #else
        //macOS/Linux:
        shutdown(clientSocket, SHUT_RDWR);
    #endif

    // Then join the receiving thread:
    receiver.join();


    // Finally close the socket and call WSACleanup() on Windows.
    closesocket(clientSocket);

    #ifdef _WIN32
        WSACleanup();
    #endif

    return 0;
}

//This method implement the background receiving loop.
void receiveMessages(Socket clientSocket){


    char buffer[4096];


    while(true){

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

        if(bytesReceived > 0){

            std::lock_guard<std::mutex> lock(outputMutex);
            std::string message(buffer, bytesReceived);
            std::cout<< message<<std::endl;

        }else if(bytesReceived == 0){

            std::lock_guard<std::mutex> lock(outputMutex);
            std::cout<<"server disconnected"<<std::endl;
            break;

        }else{

            std::lock_guard<std::mutex> lock(outputMutex);
            std::cout<<"error on receiving message"<<std::endl;
            break;

        }

    }

    //Set connected to false when the server disconnects or recv() fails.
    connected =false;

}

// Parse and validate the optional port argument.
bool parsePort(const char* text, unsigned short& port){

    try{

        int portId = std::stoi(text);
        // Convert text to an integer and validate the range 1-65535.

        if(portId > 0 && portId < 65536 ){

            port = static_cast<unsigned short>(portId);
            return true;

        }

    }catch(const std::exception& e){
        return false;
    }

    return false;
}
