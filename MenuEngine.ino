#include "MenuEngine.h"
#include "StateEngine.h"
#include "CalculationEngine.h"

// MAIN MENU 

const char *mainMenuItems[] =
{
    "Theorems",
    "Laws",
    "DC Network",
    "AC Network",
    "Calculator",
    "Settings",
    "About"
}; 


MenuState currentMenu = MENU_MAIN;

const int MAIN_MENU_COUNT = 7;
int mainMenuSelected = 0; 

// THEOREM MENU
const char *theoremItems[] =
{
    "Eq Resistance",
    "Thevenin",
    "Norton",
    "Max Power",
    "Superposition",
    "Back"
}; 

const int THEOREM_MENU_COUNT = 6;
int theoremSelected = 0;

const char *lawItems[] =
{
    "KCL",
    "KVL",
    "Back"
};

const int LAW_MENU_COUNT = 3;

int lawSelected = 0;  
const char *networkItems[] =
{
    "Inductor Eq",
    "Capacitor Eq",
    "Back"
};

const int NETWORK_MENU_COUNT = 3;

int networkSelected = 0; 

const char *acItems[] =
{
    "Inductive XL",
    "Capacitive XC",
    "Impedance",
    "Resonance",
    "Back"
};

const int AC_MENU_COUNT = 5;

int acSelected = 0;

// CALCULATOR MENU
const char *calcItems[] =
{
    "Add",
    "Subtract",
    "Multiply",
    "Divide",
    "Back"
};

const int CALC_MENU_COUNT = 5;

int calcSelected = 0;

// CALCULATOR OPERATION MENU (for continuation)
const char *calcOperationItems[] =
{
    "Add",
    "Subtract",
    "Multiply",
    "Divide",
    "Back"
};

const int CALC_OPERATION_MENU_COUNT = 5;

int calcOperationSelected = 0;

// FUNCTIONS (same as before)
void drawMenu(String title, const char *items[], int itemCount, int selected)
{
    beginScreen();
    drawHeader(title);

    u8g2.setFont(u8g2_font_6x12_tf);

    int startY = 20;
    int lineGap = 9;
    int maxVisible = 5;

    int firstVisible = 0;
    if (selected >= maxVisible)
    {
        firstVisible = selected - maxVisible + 1;
    }

    int visibleCount = min(itemCount, maxVisible);
    int y = startY;

    for (int i = 0; i < visibleCount; i++)
    {
        int index = firstVisible + i;
        if (index >= itemCount)
            break;

        if (index == selected)
        {
            u8g2.drawBox(4, y - 8, 120, 10);
            u8g2.setDrawColor(0);
            u8g2.drawStr(8, y, ">");
            u8g2.drawStr(18, y, items[index]);
            u8g2.setDrawColor(1);
        }
        else
        {
            u8g2.drawStr(18, y, items[index]);
        }

        y += lineGap;
    }

    drawFooter("2/8 Move", "# Select");
    endScreen();
}

void menuUp(int &selected, int itemCount)
{
    if (selected == 0)
        selected = itemCount - 1;
    else
        selected--;
}

void menuDown(int &selected, int itemCount)
{
    selected++;
    if (selected >= itemCount)
        selected = 0;
} 

void selectMenu()
{
    switch(currentMenu)
    {
        //--------------------------------------------------
        // MAIN MENU
        //--------------------------------------------------
        case MENU_MAIN:

            switch(mainMenuSelected)
            {
                case 0:
                    currentMenu = MENU_THEOREMS;
                    break;

                case 1:
                    currentMenu = MENU_LAWS;
                    break;

                case 2:
                    currentMenu = MENU_DC;
                    break;

                case 3:
                    currentMenu = MENU_AC;
                    break;

                case 4:
                    currentMenu = MENU_CALCULATOR;
                    break;

                case 5:
                    drawMessageBox("SETTINGS","Coming Soon");
                    break;

                case 6:
                    drawMessageBox("ABOUT","Version 2.0");
                    break;
            }

            break;

        //--------------------------------------------------
        // THEOREMS
        //--------------------------------------------------

        case MENU_THEOREMS:

    switch(theoremSelected)
    {
        case 0:
            startCalculation(CALC_EQ_RESISTANCE);
            currentScreen = SCREEN_INPUT;
            break;

        case 1:
            startCalculation(CALC_THEVENIN);
            currentScreen = SCREEN_INPUT;
            break;

        case 2:
            startCalculation(CALC_NORTON);
            currentScreen = SCREEN_INPUT;
            break;

        case 3:
            startCalculation(CALC_MAX_POWER);
            currentScreen = SCREEN_INPUT;
            break;

        case 4:
            startCalculation(CALC_SUPERPOSITION);
            currentScreen = SCREEN_INPUT;
            break;

        case 5:
            currentMenu = MENU_MAIN;
            break;
    }

    break;

        //--------------------------------------------------
        // LAWS
        //--------------------------------------------------

        case MENU_LAWS:

            switch(lawSelected)
            {
                case 0:
                    startCalculation(CALC_KCL);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 1:
                    startCalculation(CALC_KVL);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 2:
                    currentMenu = MENU_MAIN;
                    break;
            }

            break;

        //--------------------------------------------------
        // DC
        //--------------------------------------------------

        case MENU_DC:

            switch(networkSelected)
            {
                case 0:
                    startCalculation(CALC_INDUCTOR_EQ);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 1:
                    startCalculation(CALC_CAPACITOR_EQ);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 2:
                    currentMenu = MENU_MAIN;
                    break;
            }

            break;

        //--------------------------------------------------
        // AC
        //--------------------------------------------------

        case MENU_AC:

            switch(acSelected)
            {
                case 0:
                    startCalculation(CALC_INDUCTIVE_XL);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 1:
                    startCalculation(CALC_CAPACITIVE_XC);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 2:
                    startCalculation(CALC_IMPEDANCE);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 3:
                    startCalculation(CALC_RESONANCE);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 4:
                    currentMenu = MENU_MAIN;
                    break;
            }

            break;

        //--------------------------------------------------
        // CALCULATOR
        //--------------------------------------------------

        case MENU_CALCULATOR:

            switch(calcSelected)
            {
                case 0:
                    startCalculation(CALC_ADD);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 1:
                    startCalculation(CALC_SUBTRACT);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 2:
                    startCalculation(CALC_MULTIPLY);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 3:
                    startCalculation(CALC_DIVIDE);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 4:
                    currentMenu = MENU_MAIN;
                    break;
            }

            break;

        //--------------------------------------------------
        // CALCULATOR OPERATION (for continuation)
        //--------------------------------------------------

        case MENU_CALC_OPERATION:

            switch(calcOperationSelected)
            {
                case 0:
                    startCalculation(CALC_ADD);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 1:
                    startCalculation(CALC_SUBTRACT);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 2:
                    startCalculation(CALC_MULTIPLY);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 3:
                    startCalculation(CALC_DIVIDE);
                    currentScreen = SCREEN_INPUT;
                    break;

                case 4:
                    currentMenu = MENU_MAIN;
                    isCalculatorContinue = false;
                    calculatorResult = 0.0;
                    resetCalculation();
                    break;
            }

            break;
    }
} 

void showCurrentMenu()
{
    switch(currentMenu)
    {
        case MENU_MAIN:
            drawMenu(
                "MAIN MENU",
                mainMenuItems,
                MAIN_MENU_COUNT,
                mainMenuSelected
            );
            break;

        case MENU_THEOREMS:
            drawMenu(
                "THEOREMS",
                theoremItems,
                THEOREM_MENU_COUNT,
                theoremSelected
            );
            break;

        case MENU_CALCULATOR:
            drawMenu(
                "CALCULATOR",
                calcItems,
                CALC_MENU_COUNT,
                calcSelected
            );
            break;

        case MENU_CALC_OPERATION:
            drawMenu(
                "SELECT OPERATION",
                calcOperationItems,
                CALC_OPERATION_MENU_COUNT,
                calcOperationSelected
            );
            break;

        case MENU_LAWS:
            drawMenu(
                "LAWS",
                lawItems,
                LAW_MENU_COUNT,
                lawSelected
            );
            break;

        case MENU_DC:
            drawMenu(
                "DC NETWORK",
                networkItems,
                NETWORK_MENU_COUNT,
                networkSelected
            );
            break;

        case MENU_AC:
            drawMenu(
                "AC NETWORK",
                acItems,
                AC_MENU_COUNT,
                acSelected
            );
            break;

        default:
            break;
    }
}