#include "ServerClient.h"


ServerClient::ServerClient(int argc, char* argv[]){
    initializeConnection(argc,argv);
}
ServerClient::~ServerClient(){
    disconnect();
}
void ServerClient::receiveMessages(){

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
void ServerClient::sendMessages(std::string message){

    std::string outgoing = message +"\n";

    std::lock_guard<std::mutex> lock(messageMutex);

    sizet totalCharSent=0;

    while(totalCharSent < outgoing.size()){
        int bytesSent = send(clientSocket, outgoing..c_str(), totalCharSent,static_cast<int>(outgoing.size()-totalCharSent), 0);

        if(bytesSent <=0 ){
            return false;
        }

        totalCharSent += outgoing;
    }
    return true;
}
void ServerClient::disconnect(){

}

void ServerClient::initializeConnection(int argc, char* argv[]){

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
    std::thread receiver(ServerClient::receiveMessages, clientSocket);

}

// Parse the optional port argument.
bool ServerClient::parsePort(const char *text, unsigned short &port){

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
