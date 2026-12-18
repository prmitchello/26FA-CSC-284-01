#pragma once

#include <curses.h>

class ChatWindows {

    private:

        WINDOW* mainWin;
        WINDOW* mainInner;

        WINDOW* bottomWin;
        WINDOW* bottomInner;

        WINDOW* leftWin;
        WINDOW* leftInner;

        WINDOW* rightWin;
        WINDOW* rightInner;

public:

        ChatWindows();

        void initialize();

        WINDOW* getTopicsWindow();

        WINDOW* getMainWindow();

        WINDOW* getChatWindow();

        WINDOW* getFriendsWindow();

};

