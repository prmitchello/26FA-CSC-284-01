#pragma once

#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdlib>
#include <cstring>

class ServerClient{

    private:

        std::atomic<bool> connected;
        std::mutex messageMutex;
        std::queue<string> incomingMessages;

    public:
        ServerClient(int argc, char* argv[]);
        ~ServerClient();
        void receiveMessages();
        bool sendMessages();
        void initializeConnection(int argc, char* argv[]);
        void disconnect();
        bool parsePort(const char *text, unsigned short &port);

};
