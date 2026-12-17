#include "User.h"

User::User(Socket s){
    userSocket = s;
}
void User::setUser(std::string name){
    std::lock_guard<std::mutex> lock(userMutex);
    this->name = name;
}
std::string User::getName(){
    std::lock_guard<std::mutex> lock(userMutex);
    return name;
}
void User::setCurrentRoom(std::string currentRoom){
    std::lock_guard<std::mutex> lock(userMutex);
    this->currentRoom = currentRoom;
}
std::string User::getCurrentRoom(){
    std::lock_guard<std::mutex> lock(userMutex);
    return currentRoom;
}
Socket User::getSocket(){
    return userSocket;
}
