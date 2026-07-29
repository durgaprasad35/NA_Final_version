/*****************************************************************
 *          Network Analysis Calculator V2.0
 *---------------------------------------------------------------
 * Main Application File
 *
 * This file contains:
 *  • Hardware Initialization
 *  • Global Objects
 *  • setup()
 *  • loop()
 *
 * All UI, Menu, Input and Calculation logic is implemented
 * in separate .ino tabs.
 *****************************************************************/

#include <Wire.h>
#include <U8g2lib.h>
#include <Keypad.h>
#include "MenuEngine.h"
#include "StateEngine.h"
#include "CalculationEngine.h"
/*****************************************************************
 * OLED CONFIGURATION
 *****************************************************************/

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT   64

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

/*****************************************************************
 * KEYPAD CONFIGURATION
 *****************************************************************/

const byte ROWS = 4;
const byte COLS = 3;

char keys[ROWS][COLS] =
{
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'},
    {'*','0','#'}
};

/* Verified Keypad Mapping */

byte rowPins[ROWS] =
{
    33,
    19,
    18,
    26
};

byte colPins[COLS] =
{
    25,
    32,
    27
};

Keypad keypad =
Keypad(
    makeKeymap(keys),
    rowPins,
    colPins,
    ROWS,
    COLS
);

/*****************************************************************
 * GLOBAL VARIABLES
 *****************************************************************/

bool systemReady = false;

/*****************************************************************
 * SETUP
 *****************************************************************/

void setup()
{
    Serial.begin(115200);

    Wire.begin(21,22);

    initDisplay();

    initKeypad();

    splashScreen();

    loadingAnimation();

    selfTest();

    systemReady = true;
}

/*****************************************************************
 * LOOP
 *****************************************************************/

void loop()
{
    if(!systemReady)
        return;

    switch(currentScreen)
    {
        case SCREEN_MENU:
            handleMenu();
            break;

        case SCREEN_INPUT:
            handleInput();
            break;

        case SCREEN_RESULT:
            handleResult();
            break;

        case SCREEN_MESSAGE:
            handleMessage();
            break;
    }
}