/*****************************************************************
 * Calculation Engine
 *---------------------------------------------------------------
 * All calculation logic adapted from upgraded.ino
 * Redesigned for state-machine driven keypad input
 *****************************************************************/

#include "CalculationEngine.h"

//============================
// Global Variables
//============================

CalculationID currentCalculation = CALC_NONE;
int calculationStep = 0;
float inputValues[10];
int inputCount = 0;
String inputLabels[10];

// Calculation-specific variables
float eq_res = 0;
float lastCalculatorResult = 0.0;  // Stores result for calculator continuation
float total_sum = 0;
int num_inputs = 0;
int inputs_received = 0;

//============================
// Main Calculation Controller
//============================

void startCalculation(CalculationID calcID)
{
    currentCalculation = calcID;
    calculationStep = 0;
    inputCount = 0;
    eq_res = 0;
    total_sum = 0;
    num_inputs = 0;
    inputs_received = 0;

    // Initialize input prompts based on calculation type
    switch(calcID)
    {
        case CALC_EQ_RESISTANCE:
            inputLabels[0] = "Enter R1 (Ohm)";
            break;

        case CALC_THEVENIN:
            inputLabels[0] = "Enter Rth (Ohm)";
            inputLabels[1] = "Enter Vth (V)";
            inputLabels[2] = "Enter RL (Ohm)";
            break;

        case CALC_NORTON:
            inputLabels[0] = "Enter Rn (Ohm)";
            inputLabels[1] = "Enter Vth (V)";
            inputLabels[2] = "Enter RL (Ohm)";
            break;

        case CALC_MAX_POWER:
            inputLabels[0] = "Enter Vth (V)";
            inputLabels[1] = "Enter Rth (Ohm)";
            inputLabels[2] = "Enter RL (Ohm)";
            break;

        case CALC_SUPERPOSITION:
            inputLabels[0] = "Num Sources";
            inputLabels[1] = "Total R (Ohm)";
            break;

        case CALC_KCL:
            inputLabels[0] = "Num Currents";
            break;

        case CALC_KVL:
            inputLabels[0] = "Num Voltages";
            break;

        case CALC_INDUCTOR_EQ:
            inputLabels[0] = "Enter L1 (H)";
            break;

        case CALC_CAPACITOR_EQ:
            inputLabels[0] = "Enter C1 (F)";
            break;

        case CALC_INDUCTIVE_XL:
            inputLabels[0] = "Frequency (Hz)";
            inputLabels[1] = "Inductance (H)";
            break;

        case CALC_CAPACITIVE_XC:
            inputLabels[0] = "Frequency (Hz)";
            inputLabels[1] = "Capacitance (F)";
            break;

        case CALC_IMPEDANCE:
            inputLabels[0] = "R (Ohm)";
            inputLabels[1] = "XL (Ohm)";
            inputLabels[2] = "XC (Ohm)";
            break;

        case CALC_RESONANCE:
            inputLabels[0] = "L (Henry)";
            inputLabels[1] = "C (Farad)";
            break;

        case CALC_ADD:
            if(isCalculatorContinue)
            {
                inputLabels[0] = "Second Number";
                inputValues[0] = calculatorResult;  // Use stored result as first number
                inputCount = 1;  // Start at 1 so next input goes to inputValues[1]
            }
            else
            {
                inputLabels[0] = "First Number";
                inputLabels[1] = "Second Number";
            }
            break;

        case CALC_SUBTRACT:
            if(isCalculatorContinue)
            {
                inputLabels[0] = "Second Number";
                inputValues[0] = calculatorResult;  // Use stored result as first number
                inputCount = 1;  // Start at 1 so next input goes to inputValues[1]
            }
            else
            {
                inputLabels[0] = "First Number";
                inputLabels[1] = "Second Number";
            }
            break;

        case CALC_MULTIPLY:
            if(isCalculatorContinue)
            {
                inputLabels[0] = "Second Number";
                inputValues[0] = calculatorResult;  // Use stored result as first number
                inputCount = 1;  // Start at 1 so next input goes to inputValues[1]
            }
            else
            {
                inputLabels[0] = "First Number";
                inputLabels[1] = "Second Number";
            }
            break;

        case CALC_DIVIDE:
            if(isCalculatorContinue)
            {
                inputLabels[0] = "Second Number";
                inputValues[0] = calculatorResult;  // Use stored result as first number
                inputCount = 1;  // Start at 1 so next input goes to inputValues[1]
            }
            else
            {
                inputLabels[0] = "First Number";
                inputLabels[1] = "Second Number";
            }
            break;
            break;


        default:
            break;
    }
}

void processCalculationInput(float value)
{
    inputValues[inputCount++] = value;

    switch(currentCalculation)
    {
        case CALC_EQ_RESISTANCE:
            calc_equivalentResistance();
            break;

        case CALC_THEVENIN:
            calc_thevenin();
            break;

        case CALC_NORTON:
            calc_norton();
            break;

        case CALC_MAX_POWER:
            calc_maxPower();
            break;

        case CALC_SUPERPOSITION:
            calc_superposition();
            break;

        case CALC_KCL:
            calc_kcl();
            break;

        case CALC_KVL:
            calc_kvl();
            break;

        case CALC_INDUCTOR_EQ:
            calc_inductorEquivalent();
            break;

        case CALC_CAPACITOR_EQ:
            calc_capacitorEquivalent();
            break;

        case CALC_INDUCTIVE_XL:
            calc_inductiveReactance();
            break;

        case CALC_CAPACITIVE_XC:
            calc_capacitiveReactance();
            break;

        case CALC_IMPEDANCE:
            calc_impedance();
            break;

        case CALC_RESONANCE:
            calc_resonance();
            break;

        case CALC_ADD:
            calc_add();
            break;

        case CALC_SUBTRACT:
            calc_subtract();
            break;

        case CALC_MULTIPLY:
            calc_multiply();
            break;

        case CALC_DIVIDE:
            calc_divide();
            break;

        default:
            break;
    }
}

void resetCalculation()
{
    currentCalculation = CALC_NONE;
    calculationStep = 0;
    inputCount = 0;
    eq_res = 0;
    total_sum = 0;
    num_inputs = 0;
    inputs_received = 0;
}

//============================
// THEOREM CALCULATIONS
//============================

void calc_equivalentResistance()
{
    if(calculationStep == 0)
    {
        // First resistance received
        eq_res = inputValues[0];
        calculationStep = 1;

        // Show choice screen: series or parallel
        drawMessageBox("CHOICE", "8=Series 2=Parallel");
        currentScreen = SCREEN_MESSAGE;
        return;
    }
    else if(calculationStep == 2 || calculationStep == 3)
    {
        // Next resistance value received after choosing series/parallel
        float r_next = inputValues[inputCount - 1];

        if(calculationStep == 2)
        {
            eq_res = series(eq_res, r_next);
        }
        else if(calculationStep == 3)
        {
            eq_res = parallel(eq_res, r_next);
        }

        // Show updated result and ask to continue
        drawResultBox("Req", eq_res, "Ohm");
        delay(1500);
        drawMessageBox("CONTINUE?", "8=Yes 2=No");
        calculationStep = 4;
        currentScreen = SCREEN_MESSAGE;
        return;
    }
    else if(calculationStep == 4)
    {
        // User chose to add another or finish
        // If adding another, go back to choice screen
        calculationStep = 1;
        drawMessageBox("CHOICE", "8=Series 2=Parallel");
        currentScreen = SCREEN_MESSAGE;
        return;
    }
}

void calc_thevenin()
{
    if(inputCount < 3)
    {
        // Still collecting inputs
        currentScreen = SCREEN_INPUT;
        return;
    }

    // All inputs received: Rth, Vth, RL
    float Rth = inputValues[0];
    float Vth = inputValues[1];
    float RL = inputValues[2];

    float IL = Vth / (Rth + RL);

    drawResultBox("IL", IL, "A");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_norton()
{
    if(inputCount < 3)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float Rn = inputValues[0];
    float Vth = inputValues[1];
    float RL = inputValues[2];

    float In = Vth / Rn;
    float IL = In * (Rn / (Rn + RL));

    drawResultBox("IL", IL, "A");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_maxPower()
{
    if(inputCount < 3)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float Vth = inputValues[0];
    float Rth = inputValues[1];
    float RL = inputValues[2];

    float IL = Vth / (Rth + RL);

    drawResultBox("IL", IL, "A");
    delay(2000);

    if(isCloseToZero(Rth - RL))
    {
        drawMessageBox("VERIFIED", "Max Power Transfer");
    }
    else
    {
        drawMessageBox("NOT VERIFIED", "Rth != RL");
    }

    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_superposition()
{
    if(calculationStep == 0)
    {
        // Received number of sources
        num_inputs = (int)inputValues[0];
        calculationStep = 1;
        currentScreen = SCREEN_INPUT;
        return;
    }
    else if(calculationStep == 1)
    {
        // Received total resistance
        float total_R = inputValues[1];
        calculationStep = 2;
        inputs_received = 0;
        inputLabels[2] = "Enter V1 (V)";
        currentScreen = SCREEN_INPUT;
        return;
    }
    else if(calculationStep == 2)
    {
        // Receiving voltage sources one by one
        inputs_received++;

        float V = inputValues[1 + inputs_received];
        float total_R = inputValues[1];
        float I = V / total_R;

        total_sum += I;

        if(inputs_received < num_inputs)
        {
            // Ask for next voltage
            inputLabels[2 + inputs_received] = "Enter V" + String(inputs_received + 1) + " (V)";
            currentScreen = SCREEN_INPUT;
            return;
        }
        else
        {
            // All voltages received
            drawResultBox("I Total", total_sum, "A");
            delay(3000);

            currentScreen = SCREEN_MENU;
            resetCalculation();
        }
    }
}

//============================
// LAW CALCULATIONS
//============================

void calc_kcl()
{
    if(calculationStep == 0)
    {
        // Received number of currents
        num_inputs = (int)inputValues[0];
        calculationStep = 1;
        inputs_received = 0;
        inputLabels[1] = "Enter I1 (A)";
        currentScreen = SCREEN_INPUT;
        return;
    }
    else if(calculationStep == 1)
    {
        // Receiving currents one by one
        inputs_received++;

        total_sum += inputValues[inputs_received];

        if(inputs_received < num_inputs)
        {
            inputLabels[1 + inputs_received] = "Enter I" + String(inputs_received + 1) + " (A)";
            currentScreen = SCREEN_INPUT;
            return;
        }
        else
        {
            // All currents received
            drawResultBox("Sum I", total_sum, "A");
            delay(3000);

            currentScreen = SCREEN_MENU;
            resetCalculation();
        }
    }
}

void calc_kvl()
{
    if(calculationStep == 0)
    {
        // Received number of voltages
        num_inputs = (int)inputValues[0];
        calculationStep = 1;
        inputs_received = 0;
        inputLabels[1] = "Enter V1 (V)";
        currentScreen = SCREEN_INPUT;
        return;
    }
    else if(calculationStep == 1)
    {
        // Receiving voltages one by one
        inputs_received++;

        total_sum += inputValues[inputs_received];

        if(inputs_received < num_inputs)
        {
            inputLabels[1 + inputs_received] = "Enter V" + String(inputs_received + 1) + " (V)";
            currentScreen = SCREEN_INPUT;
            return;
        }
        else
        {
            // All voltages received
            if(isCloseToZero(total_sum))
            {
                drawMessageBox("KVL VERIFIED", formatFloat(total_sum, 2));
            }
            else
            {
                drawMessageBox("NOT VERIFIED", "Sum=" + formatFloat(total_sum, 2));
            }

            delay(3000);

            currentScreen = SCREEN_MENU;
            resetCalculation();
        }
    }
}

//============================
// DC NETWORK (L/C) CALCULATIONS
//============================

void calc_inductorEquivalent()
{
    if(calculationStep == 0)
    {
        // First inductance received
        eq_res = inputValues[0];
        calculationStep = 1;

        drawMessageBox("CHOICE", "8=Series 2=Parallel");
        currentScreen = SCREEN_MESSAGE;
        return;
    }
    else if(calculationStep == 2 || calculationStep == 3)
    {
        float L_next = inputValues[inputCount - 1];

        if(calculationStep == 2)
        {
            eq_res = series(eq_res, L_next);
        }
        else if(calculationStep == 3)
        {
            eq_res = parallel(eq_res, L_next);
        }

        drawResultBox("Leq", eq_res, "H");
        delay(1500);
        drawMessageBox("CONTINUE?", "8=Yes 2=No");
        calculationStep = 4;
        currentScreen = SCREEN_MESSAGE;
        return;
    }
}

void calc_capacitorEquivalent()
{
    if(calculationStep == 0)
    {
        // First capacitance received
        eq_res = inputValues[0];
        calculationStep = 1;

        drawMessageBox("CHOICE", "8=Series 2=Parallel");
        currentScreen = SCREEN_MESSAGE;
        return;
    }
    else if(calculationStep == 2 || calculationStep == 3)
    {
        float C_next = inputValues[inputCount - 1];

        // For capacitors: series uses parallel formula, parallel uses series formula
        if(calculationStep == 2)
        {
            // Series capacitors
            eq_res = parallel(eq_res, C_next);
        }
        else if(calculationStep == 3)
        {
            // Parallel capacitors
            eq_res = series(eq_res, C_next);
        }

        drawResultBox("Ceq", eq_res, "F");
        delay(1500);
        drawMessageBox("CONTINUE?", "8=Yes 2=No");
        calculationStep = 4;
        currentScreen = SCREEN_MESSAGE;
        return;
    }
}

//============================
// AC CALCULATIONS
//============================

void calc_inductiveReactance()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float f = inputValues[0];
    float L = inputValues[1];
    float XL = 2 * 3.1416 * f * L;

    drawResultBox("XL", XL, "Ohm");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_capacitiveReactance()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float f = inputValues[0];
    float C = inputValues[1];

    if(isCloseToZero(f * C))
    {
        drawMessageBox("ERROR", "Invalid f or C");
        delay(2000);
        currentScreen = SCREEN_MENU;
        resetCalculation();
        return;
    }

    float XC = 1 / (2 * 3.1416 * f * C);

    drawResultBox("XC", XC, "Ohm");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_impedance()
{
    if(inputCount < 3)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float R = inputValues[0];
    float XL = inputValues[1];
    float XC = inputValues[2];

    float Z = sqrt(R * R + (XL - XC) * (XL - XC));

    drawResultBox("Z", Z, "Ohm");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

void calc_resonance()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float L = inputValues[0];
    float C = inputValues[1];

    if(isCloseToZero(L * C))
    {
        drawMessageBox("ERROR", "Invalid L or C");
        delay(2000);
        currentScreen = SCREEN_MENU;
        resetCalculation();
        return;
    }

    float f0 = 1 / (2 * 3.1416 * sqrt(L * C));

    drawResultBox("f0", f0, "Hz");
    delay(3000);

    currentScreen = SCREEN_MENU;
    resetCalculation();
}

//============================
// BASIC CALCULATOR FUNCTIONS
//============================

void calc_add()
{
    // In continuation mode, inputCount starts at 1 and we need 2 total
    // In normal mode, inputCount starts at 0 and we need 2 total
    int required = 2;
    
    if(inputCount < required)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float num1 = inputValues[0];
    float num2 = inputValues[1];
    float result = num1 + num2;
    lastCalculatorResult = result;  // Store for continuation

    drawResultBox("Result", result, "");
    delay(2000);

    // Ask user to continue or exit
    drawMessageBox("CONTINUE?", "8=Yes 2=No");
    calculationStep = 10;  // Flag for waiting on continue response
    currentScreen = SCREEN_MESSAGE;
}

void calc_subtract()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float num1 = inputValues[0];
    float num2 = inputValues[1];
    float result = num1 - num2;
    lastCalculatorResult = result;  // Store for continuation

    drawResultBox("Result", result, "");
    delay(2000);

    // Ask user to continue or exit
    drawMessageBox("CONTINUE?", "8=Yes 2=No");
    calculationStep = 10;  // Flag for waiting on continue response
    currentScreen = SCREEN_MESSAGE;
}

void calc_multiply()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float num1 = inputValues[0];
    float num2 = inputValues[1];
    float result = num1 * num2;
    lastCalculatorResult = result;  // Store for continuation

    drawResultBox("Result", result, "");
    delay(2000);

    // Ask user to continue or exit
    drawMessageBox("CONTINUE?", "8=Yes 2=No");
    calculationStep = 10;  // Flag for waiting on continue response
    currentScreen = SCREEN_MESSAGE;
}

void calc_divide()
{
    if(inputCount < 2)
    {
        currentScreen = SCREEN_INPUT;
        return;
    }

    float num1 = inputValues[0];
    float num2 = inputValues[1];

    if(isCloseToZero(num2))
    {
        drawMessageBox("ERROR", "Cannot divide by 0");
        delay(2000);
        currentScreen = SCREEN_MENU;
        resetCalculation();
        return;
    }

    float result = num1 / num2;
    lastCalculatorResult = result;  // Store for continuation

    drawResultBox("Result", result, "");
    delay(2000);

    // Ask user to continue or exit
    drawMessageBox("CONTINUE?", "8=Yes 2=No");
    calculationStep = 10;  // Flag for waiting on continue response
    currentScreen = SCREEN_MESSAGE;
}
