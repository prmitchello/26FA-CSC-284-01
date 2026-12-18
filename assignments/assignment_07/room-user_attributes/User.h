#pragma once

#include <mutex>
#include <string>
#include "Server/Socket.h"

class User{

    private:

        Socket userSocket;
        std::mutex userMutex;
        std::string name;
        std::string currentRoom = "Lobby";


    public:
        User(Socket s);
        void setUser(std::string name);
        std::string getName();
        void setCurrentRoom(std::string currentRoom);
        std::string getCurrentRoom();
        Socket getSocket();
};
