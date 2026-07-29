#include "MenuEngine.h"

// MAIN MENU 

const char *mainMenuItems[] =
{
    "Theorems", 
    "EquivalentResistance"
    "Laws",
    "DC Network",
    "AC Network",
    "Settings", 
    "About"
}; 


MenuState currentMenu = MENU_MAIN;

const int MAIN_MENU_COUNT = 6;
int mainMenuSelected = 0; 

// THEOREM MENU
const char *theoremItems[] =
{
    "Ohm's Law",
    "Voltage Divider",
    "Current Divider",
    "Thevenin",
    "Norton",
    "Super position",
    "Back"
}; 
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
    "Series",
    "Parallel",
    "Star-Delta",
    "Delta-Star",
    "Back"
};

const int NETWORK_MENU_COUNT = 5;

int networkSelected = 0; 

const char *acItems[] =
{
    "Impedance",
    "Reactance",
    "Power",
    "Power Factor",
    "Back"
};

const int AC_MENU_COUNT = 5;

int acSelected = 0; 

const int THEOREM_MENU_COUNT = 6;
int theoremSelected = 0;

// FUNCTIONS (same as before)
void drawMenu(String title, const char *items[], int itemCount, int selected)
{
    beginScreen();
    drawHeader(title);

    u8g2.setFont(u8g2_font_6x12_tf);

    int y = 22;

    for (int i = 0; i < itemCount; i++)
    {
        if (i == selected)
        {
            u8g2.drawBox(4, y - 9, 120, 12);
            u8g2.setDrawColor(0);
            u8g2.drawStr(8, y, ">");
            u8g2.drawStr(18, y, items[i]);
            u8g2.setDrawColor(1);
        }
        else
        {
            u8g2.drawStr(18, y, items[i]);
        }

        y += 11;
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
                    drawMessageBox("SETTINGS","Coming Soon");
                    break;

                case 5:
                    drawMessageBox("ABOUT","Version 2.0");
                    break;
            }

            break;

        //--------------------------------------------------
        // THEOREMS
        //--------------------------------------------------

        case MENU_THEOREMS:

    Serial.println("Inside THEOREM menu");
    Serial.print("Selected = ");
    Serial.println(theoremSelected);

    switch(theoremSelected)
    {
        case 5:
            Serial.println("Back pressed");
            currentMenu = MENU_MAIN;
            break;

        default:
            Serial.println("Changing screen to INPUT");
            currentScreen = SCREEN_INPUT;
            break;
    }

    break;

        //--------------------------------------------------
        // LAWS
        //--------------------------------------------------

        case MENU_LAWS:

            switch(lawSelected)
            {
                case 2:
                    currentMenu = MENU_MAIN;
                    break;

                default:
                    drawMessageBox(
                        "LAW",
                        lawItems[lawSelected]
                    );
                    break;
            }

            break;

        //--------------------------------------------------
        // DC
        //--------------------------------------------------

        case MENU_DC:

            switch(networkSelected)
            {
                case 4:
                    currentMenu = MENU_MAIN;
                    break;

                default:
                    drawMessageBox(
                        "DC NETWORK",
                        networkItems[networkSelected]
                    );
                    break;
            }

            break;

        //--------------------------------------------------
        // AC
        //--------------------------------------------------

        case MENU_AC:

            switch(acSelected)
            {
                case 4:
                    currentMenu = MENU_MAIN;
                    break;

                default:
                    drawMessageBox(
                        "AC NETWORK",
                        acItems[acSelected]
                    );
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