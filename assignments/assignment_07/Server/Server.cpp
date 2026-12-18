#include "Server.h"


Server::Server(int argc, char* argv[]){

    //only accept cleints, if the socket setup is done properly
    if(initialize( argc,  argv)){

        createRoom("Lobby");
        createRoom("General");
        createRoom("Sports");
        createRoom("Programming");
        createRoom("Music");
        createRoom("Random");
        acceptClients();
    }

}

void Server::broadcastMessage(Socket senderSocket, const std::string &message){

    shared_ptr<User> sender = findUser(senderSocket);
    //if there's no client socket, return
    if(!sender){
        return;
    }

    std::string roomName = sender->getCurrentRoom();

    shared_ptr<Room> room = findRoom(roomName);
    //If the chatroom cant be found, return
    if(!room){
        return;
    }

    //attched the user'sname to the begin of the message
    std::string formatMessage = sender->getName() + ": " + message;

    //adding message to room history
    room->addMessages(formatMessage);

    std::vector<Socket> members = room->getMembers();

    //for loop to every client thats connect and send them the message
    for(Socket client : members){

        //don't exclude the sender from seeing their own message
        //but have a special indication that it it them sending that message
        if(client == senderSocket){
            sendToClient(client, "You: "+ message);
            continue;
        }

        sendToClient(client, formatMessage);
    }
}

bool Server::initialize(int argc, char* argv[]){

    // Support these command-line forms:
    //   ./server
    //   ./server <ip>
    //   ./server <ip> <port>
    //   ./server <ip> <port> <username>

    // Defaults:
    std::string ip = "127.0.0.1";
    unsigned short port = 54000;
    username="";

    //Read argv values and validate the port.
    if(argc > 4){

        std::cout<<"The correct usage: ./server <ip> <port>"<<std::endl;
        return false;
    }
    if(argc >= 2){

        ip=argv[1];
    }
    if(argc == 3){

        if(!parsePort(argv[2], port)){
            std::cout<<"invalid port"<<std::endl;
            return false;
        }
    }
    if(argc == 4){
        username =argv[3];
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
            return false;
        }
    #endif

    // Create the listening socket.
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET_VALUE){

        std::cerr << "Cannot create socket\n";

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;


    // Set the port using htons(port).
    // Convert the IP string into serverAddr.sin_addr using inet_pton().
    serverAddr.sin_port = htons(port);

    if( inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0){

        std::cout<<"invalid IP address"<<std::endl;
        closesocket(serverSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
    }

    //try to bind the socket, send error message if unsuccessful
    if (::bind(serverSocket, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr)) < 0) {

        std::cerr << "Bind failed\n";
        closesocket(serverSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
    }

    //start listening, send error message if unsuccessful
    if (listen(serverSocket, SOMAXCONN) < 0){

        std::cerr << "Listen failed\n";
        closesocket(serverSocket);

        #ifdef _WIN32
            WSACleanup();
        #endif

        return false;
    }

    std::cout << "Server listening on " << ip << ':' << port << '\n';

    return true;
}

void Server::acceptClients(){

    // The original starter server calls accept() only once and then closes
    // the listening socket. Change this to an infinite loop.
    while (true){

        sockaddr_in clientAddr{};
        SocketLength clientSize = sizeof(clientAddr);

        // The main server thread must return to accept() so it can accept
        // another client while existing client threads continue running.
        Socket clientSocket = accept(serverSocket, reinterpret_cast<sockaddr *>(&clientAddr), &clientSize);

        if (clientSocket == INVALID_SOCKET_VALUE){
            std::cerr << "Accept failed\n";
            continue;
        }

        char clientIp[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));

        // For every successful accept():
        //Display the client's IP address and port.
        std::cout << "Client connected from "<< clientIp << ':' << ntohs(clientAddr.sin_port) << '\n';

        std::string username = "";
        assignUsername(clientSocket, username);


        //Start a new thread to handle this client.
        std::thread worker(&Server::handleClient, this, clientSocket);

        // Pass clientSocket to handleClient().
        // Detach or otherwise manage the thread.
        worker.detach();
    }

    // The loop above runs until the server is stopped.
    // A production server would also need an orderly server-shutdown strategy.
    closesocket(serverSocket);

    #ifdef _WIN32
        WSACleanup();
    #endif
}

void Server::removeClient(Socket clientSocket){


        // Find clientSocket in clients.
        std::shared_ptr<User> user = findUser(clientSocket);

        if(user){

            //if you exist find the current room and remove user from it
            shared_ptr<Room> room = findRoom(user->getCurrentRoom());

            if(room){
                room->removeMember(clientSocket);
            }
            {
                std::lock_guard <std::mutex> lock(clientsMutex);
                // Remove the socket from the vector.
                clients.erase(clientSocket);
            }
        }


    // Close & clean up the socket.
    closesocket(clientSocket);
}

void Server::handleClient(Socket clientSocket){

    char buffer[4096];

    std::string pendingMessage;

    // This function will run in a separate thread for ONE connected client.
    while (true){

        // Repeatedly call recv() on the clientSocket
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytesReceived <= 0){
            break;
        }

        pendingMessage.append(buffer, bytesReceived);

        size_t position;

        while( (position = pendingMessage.find("\n")) != std::string::npos ){

            //find the sub-string from 0 to pos = "\n"
            //store it in a string to then braodcast to other clients
            std::string message = pendingMessage.substr(0, position);

            //erase and reset the pos, so the while loop can continue finding
            //other sub strings
            pendingMessage.erase(0, position + 1);


            //try and differentiate between regular message and commands
            if(message.rfind(".JOIN_ROOM ", 0) == 0){

                std::string roomName = message.substr(11);

                if(!joinRoom(clientSocket, roomName)){
                    sendToClient(clientSocket, "ERROR: room could not be joined\n");
                }

                //we have e way to exit the program
            }else if(message == ".EXIT"){

                removeClient(clientSocket);
                return;
            }else{

                //send a regular message
                broadcastMessage(clientSocket, message + "\n");
            }



        }

    }
    //socket removal and cleanup
    removeClient(clientSocket);
}

// Parse the optional port argument.
bool Server::parsePort(const char *text, unsigned short &port){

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

bool Server::joinRoom(Socket userSocket, std::string roomName){

    shared_ptr<User> user = findUser(userSocket);
    //if there's no client socket, return
    if(!user){
        return false;
    }

    shared_ptr<Room> newRoom = findRoom(roomName);
    //If the chatroom cant be found, return
    if(!newRoom){
        return false;
    }

    std::string old_Room = user->getCurrentRoom();

    if(old_Room == roomName){
        std::cout<<"already in the room"<<endl;
        return true;
    }

    //removing the user from the old room chat
    shared_ptr<Room> oldRoom = findRoom(old_Room);
    if(oldRoom){
        oldRoom->removeMember(userSocket);
    }

    //add the new user to room
    newRoom->addMember(userSocket);
    user->setCurrentRoom(roomName);

    sendToClient(userSocket, "JOINED: "+ roomName + "\n");


    //the user gets to see the previous messages sent
    sendRoomHistory(userSocket, roomName);


    return true;
}

void Server::sendToClient(Socket clientSocket, std::string message){
    size_t totalSent =0;

    while(totalSent < message.size()){
        int bytesSent = send(clientSocket, message.c_str() + totalSent, static_cast<int>(message.size()-totalSent), 0);

        if(bytesSent <= 0){
            std::cout<<"message sending faillure"<<endl;
            return;
        }

        totalSent += static_cast<size_t>(bytesSent);
    }
}

void Server::sendRoomHistory(Socket userSocket, string roomName){

    shared_ptr<Room> room = findRoom(roomName);

    if(!room){
        return;
    }

    std::vector<std::string> history = room->getHistory();

    sendToClient(userSocket, "HISTORY_START\n");

    //go through the room vector storage and share it all with the client
    for(std::string messages : history){
        sendToClient(userSocket, messages);
    }

    sendToClient(userSocket, "HISTORY_END\n");
}

void Server::assignUsername(Socket userSocket, std::string& username){

    std::string assigned;
    shared_ptr<User> newUser;

    {
        std::lock_guard<std::mutex> lock(clientsMutex);

        auto nameTaken = [&](std::string name){

            //loop through the User map-list
            //if names match then its already taken
            for( pair<Socket, std::shared_ptr<User>> client : clients){

               //.second refers to the second data type in the map pair
                if(client.second->getName() == name){
                    return true;
                }
            }
            return false;
        };

        if(!username.empty() && !nameTaken(username)){
            assigned = username;
        }else{
            int userNumber = static_cast<int>(clients.size()+1);


            assigned = "anon" + std::to_string(userNumber);

            while(nameTaken(assigned)){
                ++userNumber;
                assigned = "anon" + std::to_string(userNumber);
            }
        }


        //register the new user
        newUser = std::make_shared<User>(userSocket);
        newUser->setUser(assigned);
        newUser->setCurrentRoom("Lobby");

        //add user to the map list of existing users
        clients[userSocket] = newUser;

    }


    //add the user to the lobby
    shared_ptr<Room> room = findRoom("Lobby");

    if(room){
        room->addMember(userSocket);
    }

    sendToClient(userSocket, "USERNAME: " + assigned + "\n");

}

std::shared_ptr<User> Server::findUser(Socket user){

    std::lock_guard<std::mutex> lock(clientsMutex);

    auto it = clients.find(user);

    if(it != clients.end()){
        return it->second;
    }

    return nullptr;
}

std::shared_ptr<Room> Server::findRoom(std::string roomName){

    std::lock_guard<std::mutex> lock(roomMutex);

    auto it = rooms.find(roomName);

    if( it != rooms.end()){
        return it->second;
    }

    return nullptr;
}

void Server::createRoom(std::string roomName){

    //only one room can be create at a time
    std::lock_guard<std::mutex> lock(roomMutex);

    //we will only create it the roomName cant be found in the map list
    if(rooms.find(roomName) == rooms.end()){
        rooms[roomName] = make_shared<Room>(roomName);
    }

}

std::string Server::getuserName(){
    return username;
}

std::string Server::getClientName(Socket userSocket){

    std::shared_ptr<User> user = findUser(userSocket);

    //is findUser return false return an empty string
    if(!user){
        return "";
    }

    return user->getName();
}

