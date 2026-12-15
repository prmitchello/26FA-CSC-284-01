#include <string>
#include <mutex>
#include <set>

class Rooms{

    private:

        std::mutex chatroomMutex;
        std::string roomName;
        std::set<Socket> roomMembers;


    public:

        Rooms(std::string roomName){
            this->roomName = roomName;
        }

        void setRoomName(std::string roomName){
            this->roomName = roomName;
        }
        std::string getRoomName(){
            return roomName;
        }

        void addUser(Socket socket){
            roomMembers.insert(socket);
        }
        void removeUser(Socket socket){
            roomMembers.erase(socket);
        }

        void createRooms(std::string roomName){

        }
        void joinRooms(){

        }
        void listRoom(){

        }
        void exitRoom(){

        }
};
