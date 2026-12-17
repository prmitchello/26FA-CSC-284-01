#pragma once;

#include <vector>
#include <mutex>
#include <set>

#include "Socket.h"

class Room{

    private:

        std::mutex chatRoomMutex;
        std::string roomName;
        std::vector<std::string> roomMessage_History;
        std::set<Socket> roomMembers;

    public:
        Room(std::string roomName);
        void setRoomName(std::string );
        std::string getRoomName();
        void removeMember(Socket );
        void addMember(Socket );
        std::vector<std::string> getMembers();
        void addMessages(std::string message);
        std::vector<std::string> getHistory();
        void exitRoom();

};
