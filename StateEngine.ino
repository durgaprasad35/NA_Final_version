#include "StateEngine.h"
#include "MenuEngine.h"
#include "InputEngine.h"
#include "CalculationEngine.h"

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
    // Get the appropriate input label based on current calculation and step
    String label = "ENTER VALUE";

    if(currentCalculation != CALC_NONE && inputCount < 10)
    {
        label = inputLabels[inputCount];
    }

    float value = getFloatInput(label, "");

    // Process the input value in the calculation engine
    processCalculationInput(value);
}

void handleResult()
{

}

void handleMessage()
{
    // Wait for user key press to handle message screens
    char key = readKey();

    // Handle choice screens for equivalent resistance/inductor/capacitor
    if(currentCalculation == CALC_EQ_RESISTANCE ||
       currentCalculation == CALC_INDUCTOR_EQ ||
       currentCalculation == CALC_CAPACITOR_EQ)
    {
        if(calculationStep == 1)
        {
            // Choice screen: 8=Series, 2=Parallel
            if(key == '8')
            {
                // Series chosen
                calculationStep = 2;
                inputLabels[inputCount] = "Enter next R (Ohm)";
                if(currentCalculation == CALC_INDUCTOR_EQ)
                    inputLabels[inputCount] = "Enter next L (H)";
                if(currentCalculation == CALC_CAPACITOR_EQ)
                    inputLabels[inputCount] = "Enter next C (F)";
                currentScreen = SCREEN_INPUT;
            }
            else if(key == '2')
            {
                // Parallel chosen
                calculationStep = 3;
                inputLabels[inputCount] = "Enter next R (Ohm)";
                if(currentCalculation == CALC_INDUCTOR_EQ)
                    inputLabels[inputCount] = "Enter next L (H)";
                if(currentCalculation == CALC_CAPACITOR_EQ)
                    inputLabels[inputCount] = "Enter next C (F)";
                currentScreen = SCREEN_INPUT;
            }
        }
        else if(calculationStep == 4)
        {
            // Continue screen: 8=Yes, 2=No
            if(key == '8')
            {
                // Yes, add another
                calculationStep = 1;
                drawMessageBox("CHOICE", "8=Series 2=Parallel");
            }
            else if(key == '2')
            {
                // No, finish
                String unit = "Ohm";
                String label = "Req";
                if(currentCalculation == CALC_INDUCTOR_EQ)
                {
                    unit = "H";
                    label = "Leq";
                }
                else if(currentCalculation == CALC_CAPACITOR_EQ)
                {
                    unit = "F";
                    label = "Ceq";
                }
                drawResultBox(label, eq_res, unit);
                delay(3000);
                currentScreen = SCREEN_MENU;
                resetCalculation();
            }
        }
    }
    else
    {
        // Generic message box - any key returns to menu
        if(key != '\0')
        {
            currentScreen = SCREEN_MENU;
        }
    }
}