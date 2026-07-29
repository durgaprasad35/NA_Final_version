#ifndef STATE_ENGINE_H
#define STATE_ENGINE_H

enum ScreenState
{
    SCREEN_MENU,
    SCREEN_INPUT,
    SCREEN_RESULT,
    SCREEN_MESSAGE
};

extern ScreenState currentScreen;

void handleMenu();
void handleInput();
void handleResult();
void handleMessage();

#endif