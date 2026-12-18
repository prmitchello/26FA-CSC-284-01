/*
    Mitchello Pierre-Rene
    11/22/26
    CSC 284-01
    This application is a GUI created with the "curses" library, it allows users to chat and navigate to different
    topics and be able to view that specific tabs history and be able to add to that conversation. I use a classes and object to simplify the code and
    be better able to disect and tell what every part of the code is doing
*/

#include <iostream>
#include <vector>
#include <string>

#include <curses.h>
//OOP design importing all the window components from outside classes
#include "ChatWindows.h"
#include "RoomList.h"
#include "MessageArea.h"
#include "FriendsWindow.h"

#include "ServerClient.h"



using namespace std;


int main(int argc, char* argv[]){

    ServerClient clientServer(argc, argv);

    if(!clientServer.isConnected()){
        std::cout<<"Could not connect to the server"<<std::endl;
        return 1;
    }

    //initialize the screen
    initscr();

    //create the window object and initialize them with the correct window their responsible for
    ChatWindows ui;
    ui.initialize();

    RoomList topics;
    topics.drawLeft(ui.getTopicsWindow());

    FriendsWindow friends;
    friends.drawWindow(ui.getFriendsWindow());

    //The list of chat that the user can navigate to
    //each chat stores unique conversation chain
    MessageArea lobbyChat;
    MessageArea generalChat;
    MessageArea sportChat;
    MessageArea musicChat;
    MessageArea randomChat;
    MessageArea programmingChat;

    //when UP or DOWN arraw keys are hit the pointer reference the correct chat
    //we set the general chat as default but that changes as the user see fit
    MessageArea* activeChat=&lobbyChat;


    string input="";


    //allow keyboard input in the bottom window
    keypad(ui.getChatWindow(),true);
    //this alows main to check the server every 100ms
    wtimeout(ui.getChatWindow(),100);

    while (true){

        std::vector<std::string> messages = clientServer.getListofMessages();

        static int currentRoom =0 ;

        for(std::string message : messages){

            if(message.rfind("JOINED: ", 0)==0){
                std::string roomName = message.substr(8);

                if(roomName == "Lobby") currentRoom = 0;
                else if(roomName == "General") currentRoom = 1;
                else if(roomName == "Sports") currentRoom = 2;
                else if(roomName == "Programming") currentRoom = 3;
                else if(roomName == "Music") currentRoom = 4;
                else if(roomName == "Random") currentRoom = 5;

            }else if(message == "HISTORY_START" ){

                //this clear the curses windown before displaying history
                activeChat->clearMessages();


                continue;

            }else if( message == "HISTORY_END" ){
                //dont print the welcome or join room messages
                continue;
            }else{

                std::string username = clientServer.getUsername();

                //find which message contians my username
                if(message.rfind(username + ": ", 0) == 0){

                    //and replace that length with the word "You:""
                    message.replace(0, username.length(), "You");
                }

                switch(currentRoom){
                    case 0: lobbyChat.textInput(message); break;
                    case 1: generalChat.textInput(message); break;
                    case 2: sportChat.textInput(message); break;
                    case 3: programmingChat.textInput(message); break;
                    case 4: musicChat.textInput(message); break;
                    case 5: randomChat.textInput(message); break;
                }
            }

        }

        activeChat->drawChat(ui.getMainWindow());

        //we then read the keyboard inputs to do operation with
        int typingInput = wgetch(ui.getChatWindow());

        //user can press escape to exit
        if(typingInput ==27 ){
            break;
        }


        //depending on certain input we have to do specific tasks, --example enter should send the message
        switch(typingInput){


            case KEY_UP:
            case KEY_DOWN:{

                if(typingInput == KEY_DOWN){

                    //change the highlight amount base on the current cursor position
                    topics.selectDown();
                }else{

                    //change the highlight amount base on the current cursor position
                    topics.selectUp();
                }



                //the highlight amout correlates to specific chats, and the switch case handles the movement of chat
                switch(topics.getHighlight()){

                    case 0: activeChat = &lobbyChat; break;
                    case 1: activeChat = &generalChat; break;
                    case 2: activeChat = &sportChat; break;
                    case 3: activeChat = &programmingChat; break;
                    case 4: activeChat = &musicChat; break;
                    case 5: activeChat = &randomChat; break;
                }


                //join the selected room
                std::string roomName = topics.getSelectedRoom();

                clientServer.sendMessages(".JOIN_ROOM " + roomName);

                //draw and update the room that was selected
                topics.drawLeft(ui.getTopicsWindow());
                //point to the referenced chat
                activeChat->drawChat(ui.getMainWindow());

                //keep the cursor in the message input box
                wmove(ui.getChatWindow(),1,8);
                wrefresh(ui.getChatWindow());

                break;
            }
            case KEY_ENTER:
            case '\n':{

                //hitting ENTER only prints is the string is not empty
                if(!input.empty()){

                    clientServer.sendMessages(input);
                    activeChat->drawChat(ui.getMainWindow());
                }

                //once entered the clear the current string-building cursor, not the chat history vector
                input.clear();

                //delete enter line and mvoe the cursor to the beginning position, waitting for another typed message
                wclrtoeol(ui.getChatWindow());

                mvwprintw(ui.getChatWindow(),1,1,"Type > %s", input.c_str());

                wrefresh(ui.getChatWindow());


                break;
            }
            case KEY_BACKSPACE: //multiple cases to do the same things depending on what the laptop model registers
            case 127:
            case '\b': {

                //removes the last element in the vector unless already empty
                if(!input.empty()){
                    input.pop_back();
                }

                //wclrtoeol = window clear to end of line, literally delete everything in that line and redraw the string again minus the last element
                wclrtoeol(ui.getChatWindow());
                wmove(ui.getChatWindow(),1,2);

                //re-print the string and refresh the window to have it displayed
                mvwprintw(ui.getChatWindow(),1,1,"Type > %s", input.c_str());
                wrefresh(ui.getChatWindow());

                break;
            }

        }

        if(typingInput >=32 && typingInput <= 126){

            //cast everything to char to stop display arrow up and down input
            input+=static_cast<char>(typingInput);

            wrefresh(ui.getChatWindow());

            wclrtoeol(ui.getChatWindow());

            wmove(ui.getChatWindow(),1,1);

            mvwprintw(ui.getChatWindow(),1,1,"Type > %s",input.c_str());

            wrefresh(ui.getChatWindow());


        }
        //keep the cursor in the message input box
        wmove(ui.getChatWindow(),1 , 8 + static_cast<int>(input.length()));
        wrefresh(ui.getChatWindow());
    }

    clientServer.disconnect();
    endwin();

    return 0;

}
