#include "StateEngine.h"
#include "MenuEngine.h"
#include "InputEngine.h"
#include "CalculationEngine.h"

ScreenState currentScreen = SCREEN_MENU;

// Calculator continuation tracking
float calculatorResult = 0.0;
boolean isCalculatorContinue = false;
CalculationID calculatorOperationType = CALC_ADD;

void handleMenu()
{
    showCurrentMenu();

    char key = readKey();

    switch(key)
    {
        case '2':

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

                case MENU_CALCULATOR:
                    menuUp(calcSelected, CALC_MENU_COUNT);
                    break;

                case MENU_CALC_OPERATION:
                    menuUp(calcOperationSelected, CALC_OPERATION_MENU_COUNT);
                    break;
            }

            break;

        case '8':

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

                case MENU_CALCULATOR:
                    menuDown(calcSelected, CALC_MENU_COUNT);
                    break;

                case MENU_CALC_OPERATION:
                    menuDown(calcOperationSelected, CALC_OPERATION_MENU_COUNT);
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

    // Handle calculator continue/terminate prompt (calculationStep == 10)
    if(calculationStep == 10 && (currentCalculation == CALC_ADD || 
                                   currentCalculation == CALC_SUBTRACT ||
                                   currentCalculation == CALC_MULTIPLY ||
                                   currentCalculation == CALC_DIVIDE))
    {
        if(key == '8')
        {
            // User wants to continue - store result and show operation menu
            calculatorResult = lastCalculatorResult;  // Use the stored result
            isCalculatorContinue = true;
            inputCount = 0;
            calculationStep = 0;
            currentCalculation = CALC_ADD;  // Reset for next operation
            currentMenu = MENU_CALC_OPERATION;  // Show operation selection
            calcOperationSelected = 0;  // Reset operation menu selection
            currentScreen = SCREEN_MENU;
        }
        else if(key == '2')
        {
            // User wants to terminate
            currentScreen = SCREEN_MENU;
            isCalculatorContinue = false;
            calculatorResult = 0.0;
            resetCalculation();
        }
        return;
    }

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
                calculationStep = 1;
                drawMessageBox("CHOICE", "8=Series 2=Parallel");
            }
            else if(key == '2')
            {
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
        if(key != '\0')
        {
            currentScreen = SCREEN_MENU;
        }
    }
}