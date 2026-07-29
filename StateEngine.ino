#include "StateEngine.h"
#include "MenuEngine.h"
#include "InputEngine.h"
ScreenState currentScreen = SCREEN_MENU;

void handleMenu()
{
    showCurrentMenu();

    char key = readKey();

    switch(key)
    {
        case '8':

            switch(currentMenu)
            {
                case MENU_MAIN:
                    menuUp(mainMenuSelected, MAIN_MENU_COUNT);
                    break;

                case MENU_THEOREMS:
                    menuUp(theoremSelected, THEOREM_MENU_COUNT);
                    break;

                case MENU_LAWS:
                    menuUp(lawSelected, LAW_MENU_COUNT);
                    break;

                case MENU_DC:
                    menuUp(networkSelected, NETWORK_MENU_COUNT);
                    break;

                case MENU_AC:
                    menuUp(acSelected, AC_MENU_COUNT);
                    break;
            }

            break;

        case '2':

            switch(currentMenu)
            {
                case MENU_MAIN:
                    menuDown(mainMenuSelected, MAIN_MENU_COUNT);
                    break;

                case MENU_THEOREMS:
                    menuDown(theoremSelected, THEOREM_MENU_COUNT);
                    break;

                case MENU_LAWS:
                    menuDown(lawSelected, LAW_MENU_COUNT);
                    break;

                case MENU_DC:
                    menuDown(networkSelected, NETWORK_MENU_COUNT);
                    break;

                case MENU_AC:
                    menuDown(acSelected, AC_MENU_COUNT);
                    break;
            }

            break;

        case '#':
            selectMenu();
            break;

        case '*':
            currentMenu = MENU_MAIN;
            break;
    }
}

void handleInput()
{
    Serial.println("Inside handleInput");

    float value = getFloatInput(
        "ENTER VALUE",
        ""
    );

    drawMessageBox(
        "VALUE",
        String(value)
    );

    delay(1500);

    currentScreen = SCREEN_MENU;
}

void handleResult()
{

}

void handleMessage()
{

}