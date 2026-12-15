#include <iostream>
#include <mutex>
#include <vector>
#include <string>

#ifdef _WIN32
    #include <winsock2.h>
    using Socket = SOCKET;
else
    #include <sys/socket.h>
    using Socket = int;
#endif


class User{



    private:

        Socket clientSocket;
        std::mutex userMutex;
        std::string name;
        std::string currentRoom;
        std::vector<Socket> roomMembers;

    public:
        User(Socket s){

        }
        void setUser(std::string name){
            this->name = name;
        }
        std::string getName(){
            return name;
        }
        void setCurrentRoom(std::string currentRoom){
            this->currentRoom = currentRoom;
        }
        std::string getCurrentRoom(){
            return currentRoom;
        }
        Socket getSocket(){
            return socket;
        }



};
