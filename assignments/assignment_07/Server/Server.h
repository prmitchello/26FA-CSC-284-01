#pragma once

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <memory>

#include "Socket.h"
#include "User.h"
#include "Room.h"

using namespace std;

class Server{

    private:

        //A list of users on the server, that can be identified by their socket
        unordered_map<Socket, std::shared_ptr<User>> clients;
        //List of rooms, identified by their names
        unordered_map<std::string , shared_ptr<Room>> rooms;

        Socket serverSocket;
        std::mutex clientsMutex;
        std::mutex roomMutex;

        std::string username;

    public:

        Server(int argc, char* argv[]);


        void broadcastMessage(Socket senderSocket, const std::string &message);

        void sendToClient(Socket clientSocket, std::string message);

        bool initialize(int argc, char* argv[]);

        void acceptClients();

        void removeClient(Socket clientSocket);

        void handleClient(Socket clientSocket);

        bool parsePort(const char *text, unsigned short &port);

        void assignUsername(Socket userSocket, std::string& username);

        std::shared_ptr<User> findUser(Socket );

        void createRoom(std::string roomName);

        bool joinRoom(Socket user , std::string roomName);

        void sendRoomHistory(Socket user, std::string roomName);

        std::shared_ptr<Room> findRoom(std::string roomName);

        std::string getuserName();

        std::string getClientName(Socket userSocket);

};
