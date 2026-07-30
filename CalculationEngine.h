#ifndef CALCULATION_ENGINE_H
#define CALCULATION_ENGINE_H

//============================
// Calculation IDs
//============================

enum CalculationID
{
    // Theorems
    CALC_EQ_RESISTANCE,
    CALC_THEVENIN,
    CALC_NORTON,
    CALC_MAX_POWER,
    CALC_SUPERPOSITION,

    // Laws
    CALC_KCL,
    CALC_KVL,

    // DC Network (L/C Components)
    CALC_INDUCTOR_EQ,
    CALC_CAPACITOR_EQ,

    // AC Network
    CALC_INDUCTIVE_XL,
    CALC_CAPACITIVE_XC,
    CALC_IMPEDANCE,
    CALC_RESONANCE,

    // Basic Calculator
    CALC_ADD,
    CALC_SUBTRACT,
    CALC_MULTIPLY,
    CALC_DIVIDE,

    CALC_NONE
};

//============================
// Global Variables
//============================

extern CalculationID currentCalculation;
extern int calculationStep;

// Input storage for multi-step calculations
extern float inputValues[10];
extern int inputCount;
extern String inputLabels[10];
extern float eq_res;
extern float lastCalculatorResult;  // Stores result for calculator continuation

//============================
// Function Declarations
//============================

void startCalculation(CalculationID calcID);
void processCalculationInput(float value);
void displayCalculationResult();
void resetCalculation();

// Individual calculation functions
void calc_equivalentResistance();
void calc_thevenin();
void calc_norton();
void calc_maxPower();
void calc_superposition();
void calc_kcl();
void calc_kvl();
void calc_inductorEquivalent();
void calc_capacitorEquivalent();
void calc_inductiveReactance();
void calc_capacitiveReactance();
void calc_impedance();
void calc_resonance();

// Basic Calculator functions
void calc_add();
void calc_subtract();
void calc_multiply();
void calc_divide();

#endif
