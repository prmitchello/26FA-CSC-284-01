#include "Room.h"

Room::Room(std::string roomName){
    this->roomName = roomName;
}

void Room::setRoomName(std::string roomName){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    this->roomName = roomName;
}
std::string Room::getRoomName(){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    return roomName;
}

void Room::addMember(Socket socket){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    roomMembers.insert(socket);
}
void Room::removeMember(Socket socket){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    roomMembers.erase(socket);
}
std::vector<std::string> Room::getMembers(){
    std::lock_guard<std::mutex> lock(chatRoomMutex);

    std::vector<Socket> memberList(roomMembers.begin(),roomMembers.end());

    return memberList;

}

void Room::addMessages(std::string message){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    roomMessage_History.push_back(message);
}
std::vector<std::string> Room::getHistory(){
    std::lock_guard<std::mutex> lock(chatRoomMutex);
    return roomMessage_History;

}
void createRooms(std::string roomName){

}
void joinRooms(){

}
void listRoom(){
    for(auto :){

    }
}
void Room::exitRoom(){

}

