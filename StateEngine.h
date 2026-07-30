#ifndef STATE_ENGINE_H
#define STATE_ENGINE_H

#include "CalculationEngine.h"

enum ScreenState
{
    SCREEN_MENU,
    SCREEN_INPUT,
    SCREEN_RESULT,
    SCREEN_MESSAGE
};

extern ScreenState currentScreen;

// Calculator continuation tracking
extern float calculatorResult;
extern boolean isCalculatorContinue;
extern CalculationID calculatorOperationType;

void handleMenu();
void handleInput();
void handleResult();
void handleMessage();

#endif