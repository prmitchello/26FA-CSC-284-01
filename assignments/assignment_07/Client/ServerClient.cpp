#include "ServerClient.h"


ServerClient::ServerClient(int argc, char* argv[]){
    connected = false;
    initializeConnection(argc,argv);
}
ServerClient::~ServerClient(){
    disconnect();
}
void ServerClient::receiveMessages(){

    char buffer[4096];
    std::string pendingMessage;

    while(connected){

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

        if(bytesReceived <= 0){
            break;
        }

        pendingMessage.append(buffer,bytesReceived);


        std::size_t position;

        //Pull out every complete message
        while( (position = pendingMessage.find("\n")) != std::string::npos ){

            std::string message = pendingMessage.substr(0, position);
            pendingMessage.erase(0, position + 1);

            if(message.rfind("USERNAME: ", 0) == 0){

                std::lock_guard<std::mutex> lock(usernameMutex);
                username = message.substr(10);
            }else{
                //adding the message to the queue FIFO
                std::lock_guard<std::mutex> lock(messageMutex);
                incomingMessages.push(message);
            }
        }

    }

    //Set connected to false when the server disconnects or recv() fails.
    connected =false;
}
bool ServerClient::sendMessages(std::string message){

    if(!connected){
        return false;
    }

    std::string outgoing = message + "\n";

    std::lock_guard<std::mutex> lock(sendMutex);

    std::size_t totalCharSent=0;

    while(totalCharSent < outgoing.size()){
        int bytesSent = send(clientSocket, outgoing.c_str() + totalCharSent, static_cast<int>(outgoing.size()-totalCharSent), 0);

        if(bytesSent <=0 ){
            connected =false;
            return false;
        }

        totalCharSent += static_cast<std::size_t>(bytesSent);
    }
    return true;

}
void ServerClient::disconnect(){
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
    if(receiver.joinable()){
        receiver.join();
    }

    // Finally close the socket and call WSACleanup() on Windows.
    closesocket(clientSocket);

    #ifdef _WIN32
        WSACleanup();
    #endif
}

bool ServerClient::initializeConnection(int argc, char* argv[]){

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
        return false;

    }
    if(argc >= 2){

        ip = argv[1];

    }
    if(argc == 3){
        if(!parsePort(argv[2], port)){

            std::cout<<"invalid port"<<std::endl;
            return false;
        }
    }


    #ifdef _WIN32
        WSADATA data;
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0){
            std::cerr << "WSAStartup failed\n";
            return false;
        }
    #endif


    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET_VALUE){

        std::cerr << "Failed to create socket\n";

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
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

        return false;
    }

    //try and connect the client socket to the server
    if (connect(clientSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {

        std::cerr << "Connection failed\n";
        closesocket(clientSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
    }

    std::cout << "Connected to " << ip << ':' << port << '\n';
    connected = true;


    // Start a receiving thread AFTER the connection succeeds.
    receiver = std::thread(&ServerClient::receiveMessages, this);

    return true;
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
bool ServerClient::isConnected(){
    return connected;
}

std::vector<std::string> ServerClient::getListofMessages(){

    std::vector<std::string> messages;

    std::lock_guard<std::mutex> lock(messageMutex);

    //copy over the messages in the queue to a vector
    while(!incomingMessages.empty()){

        //the front of the contains the oldest messages
        messages.push_back(incomingMessages.front());

        incomingMessages.pop();
    }

    return messages;
}

std::string ServerClient::getUsername(){
    std::lock_guard<std::mutex> lock(usernameMutex);
    return username;
}
