PROJECT: Network Analysis Calculator V2.0

ROLE:
You are a Senior Embedded Systems Engineer and ESP32 Firmware Architect.

Your task is to complete and extend my existing project WITHOUT redesigning its architecture.

=========================================================
PROJECT OVERVIEW
================

Hardware:

* ESP32
* SH1106 / SSD1306 OLED (U8g2)
* 4x3 Matrix Keypad

Libraries:

* U8g2
* Keypad
* Wire

Current Status:
Phase 1 Complete
✓ OLED Driver
✓ Display UI
✓ Keypad Driver
✓ Menu Navigation
✓ Menu Rendering
✓ Multi-level Menus
✓ State Machine

Phase 2 Complete
✓ SCREEN_MENU
✓ SCREEN_INPUT
✓ SCREEN_RESULT
✓ SCREEN_MESSAGE
✓ StateEngine
✓ MenuEngine
✓ InputEngine Framework

Current Project Structure:

NetworkAnalysisCalculator.ino
DisplayUI.ino
InputManager.ino
MenuEngine.ino
StateEngine.ino
CalculationEngine.ino
MenuEngine.h
StateEngine.h
InputEngine.h

=========================================================
IMPORTANT RULES
===============

DO NOT:

* Rewrite architecture
* Merge files
* Create a new project
* Replace menu system
* Replace state machine
* Replace display engine
* Replace keypad engine
* Use Serial Monitor for user interaction
* Create alternative designs

ONLY:

* Extend existing architecture
* Add required functions
* Add required calculations
* Add required screens
* Use OLED + Keypad only

=========================================================
INPUT METHOD
============

All inputs must come from keypad.

Numeric Entry Example:

## ENTER R1

123.45

Keys:

0-9 -> append digit

* -> backspace

# -> confirm

Required Function:

float getFloatInput(
String title,
String unit
);

Behavior:

* Show title on OLED
* Show currently typed number
* Allow decimal point
* Backspace using *
* Confirm using #
* Return float value

=========================================================
DISPLAY FORMAT
==============

Results must be displayed in professional format.

Example:

## OHM'S LAW

V = 24.0V

Or

## THEVENIN

IL = 1.24A

Use OLED only.

=========================================================
MENU STRUCTURE
==============

MAIN MENU

1. Theorems
2. Laws
3. DC Network
4. AC Network
5. Settings
6. About

=========================================================
THEOREMS MENU
=============

Equivalent Resistance
Thevenin Theorem
Norton Theorem
Maximum Power Transfer
Superposition Theorem
Back

=========================================================
LAWS MENU
=========

KCL
KVL
Back

=========================================================
DC NETWORK MENU
===============

Series Resistance
Parallel Resistance
Star-Delta
Delta-Star
Back

=========================================================
AC NETWORK MENU
===============

Inductive Reactance
Capacitive Reactance
Impedance
Resonance Frequency
Back

=========================================================
FORMULAS TO IMPLEMENT
=====================

1. Equivalent Resistance

Series:

Req = R1 + R2 + ...

Parallel:

Req = (R1 × R2)/(R1 + R2)

Support multiple resistors.

---

2. Thevenin Theorem

Inputs:

Rth
Vth
RL

Formula:

IL = Vth / (Rth + RL)

Output:

Load Current

---

3. Norton Theorem

Inputs:

Rn
Vth
RL

Formula:

In = Vth / Rn

IL = In × (Rn/(Rn+RL))

Output:

Load Current

---

4. Maximum Power Transfer

Inputs:

Voltage
R1
R2
Rth
RL

Formula:

Vth = Voltage × (R2/(R1+R2))

Condition:

Rth == RL

Output:

MAX POWER VERIFIED

or

CONDITION NOT SATISFIED

---

5. Superposition

Inputs:

Number of Sources
Source Voltages
Resistors

Formula:

Itotal = Σ(Vi / Rtotal)

Output:

Total Current

---

6. KCL

Input:

N currents

Formula:

I1 + I2 + I3 + ...

Output:

Total Current

---

7. KVL

Input:

N voltages

Formula:

V1 + V2 + V3 + ...

If sum ≈ 0

Output:

KVL VERIFIED

Else

KVL NOT VERIFIED

---

8. Inductive Reactance

Inputs:

f
L

Formula:

XL = 2πfL

Output:

XL

---

9. Capacitive Reactance

Inputs:

f
C

Formula:

XC = 1/(2πfC)

Output:

XC

---

10. Impedance

Inputs:

R
XL
XC

Formula:

Z = √(R² + (XL-XC)²)

Output:

Z

---

11. Resonance Frequency

Inputs:

L
C

Formula:

f0 = 1/(2π√LC)

Output:

f0

=========================================================
EXPECTED OUTPUT FROM YOU
========================

Generate code in phases:

Step 1:
Create InputEngine

Step 2:
Create CalculationEngine

Step 3:
Connect MenuEngine selections

Step 4:
Connect StateEngine transitions

Step 5:
Add Result Screens

For every phase:

* Explain where code goes
* Specify filename
* Specify function names
* Specify modifications required

Never rewrite existing working modules.

Always build on top of existing architecture.

===========================
## Important messsage
========================= 
    Use the formulas from my prototype code only as mathematical references. Do NOT copy the menu system, serial-input system, blocking loops, or readText/readNumber architecture. Integrate every calculator into my existing Menu Engine + State Engine + Input Engine architecture.