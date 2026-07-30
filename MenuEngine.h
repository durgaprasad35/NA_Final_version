#ifndef MENU_ENGINE_H
#define MENU_ENGINE_H

//============================
// Menu State
//============================

enum MenuState
{
    MENU_MAIN,
    MENU_THEOREMS,
    MENU_LAWS,
    MENU_DC,
    MENU_AC,
    MENU_CALCULATOR,
    MENU_CALC_OPERATION,
    MENU_SETTINGS,
    MENU_ABOUT
};

extern MenuState currentMenu;

//============================
// Main Menu
//============================

extern const char *mainMenuItems[];
extern const int MAIN_MENU_COUNT;
extern int mainMenuSelected;

//============================
// Theorem Menu
//============================

extern const char *theoremItems[];
extern const int THEOREM_MENU_COUNT;
extern int theoremSelected;

//============================
// Law Menu
//============================

extern const char *lawItems[];
extern const int LAW_MENU_COUNT;
extern int lawSelected;

//============================// Calculator Menu
//============================

extern const char *calcItems[];
extern const int CALC_MENU_COUNT;
extern int calcSelected;

//============================
// Calculator Operation Menu (for continuation)
//============================

extern const char *calcOperationItems[];
extern const int CALC_OPERATION_MENU_COUNT;
extern int calcOperationSelected;

//============================
// DC Network Menu
//============================

extern const char *networkItems[];
extern const int NETWORK_MENU_COUNT;
extern int networkSelected;

//============================
// AC Menu
//============================

extern const char *acItems[];
extern const int AC_MENU_COUNT;
extern int acSelected;

//============================
// Functions
//============================

void drawMenu(String title, const char *items[], int itemCount, int selected);

void menuUp(int &selected, int itemCount);
void menuDown(int &selected, int itemCount);

void showCurrentMenu();
void selectMenu();

#endif