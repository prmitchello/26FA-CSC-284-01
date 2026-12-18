#pragma once

#include <iostream>
#include <string>
#include <mutex>
#include <atomic>
#include <cstring>
#include <queue>
#include <thread>
#include <vector>

#include "Server/Socket.h"

class ServerClient{

    private:
        Socket clientSocket;
        std::thread receiver;
        std::atomic<bool> connected;
        std::mutex messageMutex;
        std::mutex sendMutex;
        std::mutex usernameMutex;
        std::queue<std::string> incomingMessages;
        std::string username;

    public:
        ServerClient(int argc, char* argv[]);
        ~ServerClient();
        void receiveMessages();
        bool sendMessages(std::string );
        bool initializeConnection(int argc, char* argv[]);
        void disconnect();
        bool parsePort(const char *text, unsigned short &port);
        bool isConnected();
        std::vector<std::string> getListofMessages();
        std::string getUsername();

};
