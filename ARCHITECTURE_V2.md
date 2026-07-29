# Network Analysis Calculator V2.0 - Architecture

## System Architecture Diagram

```
┌─────────────────────────────────────────────────────────────┐
│         NetworkAnalysisCalculator.ino (Main Entry)          │
│  • Hardware init (OLED, Keypad, I2C)                        │
│  • Boot sequence (Splash, Loading, Self-test)               │
│  • Main loop with state machine dispatcher                  │
└─────────────────┬───────────────────────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────────────────────┐
│              StateEngine.ino (State Machine)                 │
│  States: MENU → INPUT → RESULT → MESSAGE                    │
│  • handleMenu()    - Navigation & selection                 │
│  • handleInput()   - Value entry & validation               │
│  • handleResult()  - Show calculation results               │
│  • handleMessage() - Choice screens & prompts               │
└──────┬──────────┬──────────┬──────────┬─────────────────────┘
       │          │          │          │
       ▼          ▼          ▼          ▼
   ┌───────┐ ┌─────────┐ ┌──────────┐ ┌──────────┐
   │ Menu  │ │  Input  │ │  Calc    │ │ Display  │
   │Engine │ │ Engine  │ │  Engine  │ │   UI     │
   └───────┘ └─────────┘ └──────────┘ └──────────┘
```

## Module Responsibilities

### 1. **StateEngine** (Controller)
```
File: StateEngine.h, StateEngine.ino
Purpose: Central state machine coordinator
├── Manages 4 screen states
├── Routes keypad input to appropriate handlers
├── Coordinates between Menu, Input, Calc, and Display
└── Handles state transitions
```

### 2. **MenuEngine** (Navigation)
```
File: MenuEngine.h, MenuEngine.ino
Purpose: Hierarchical menu system
├── Main Menu (6 items)
│   ├── Theorems (5 calculations + Back)
│   ├── Laws (2 calculations + Back)
│   ├── DC Network (2 calculations + Back)
│   ├── AC Network (4 calculations + Back)
│   ├── Settings
│   └── About
├── Menu navigation (up/down/select/back)
├── Visual selection rendering
└── Maps selections → CalculationIDs
```

### 3. **CalculationEngine** (Business Logic)
```
File: CalculationEngine.h, calculations.ino
Purpose: All calculation implementations
├── 13 Calculation Functions:
│   ├── Theorems (5)
│   ├── Laws (2)
│   ├── L/C Equivalents (2)
│   └── AC Analysis (4)
├── Multi-step input handling
├── Series/Parallel choice logic
└── Result computation & display
```

### 4. **DisplayUI** (Presentation)
```
File: DisplayUI.ino
Purpose: OLED rendering layer
├── Screen primitives (frame, header, footer)
├── 7 Screen types:
│   ├── Splash screen
│   ├── Loading animation
│   ├── Self-test screen
│   ├── Menu screen
│   ├── Input screen
│   ├── Result screen
│   └── Message screen
└── Text centering & formatting
```

### 5. **InputEngine** (User Input)
```
File: InputEngine.h, InputEngine.ino
Purpose: Numeric input handler
├── Accepts 0-9 digits
├── Decimal point support
├── Backspace (*) and confirm (#)
├── Real-time display feedback
└── Float conversion
```

### 6. **InputManager** (Hardware Interface)
```
File: InputManager.ino
Purpose: Low-level keypad interface
├── Keypad initialization
├── Blocking key read
└── Hardware abstraction
```

### 7. **Utilities** (Helpers)
```
File: Utilities.ino
Purpose: Reusable math & formatting
├── series(a, b)
├── parallel(a, b)
├── formatFloat(value, decimals)
├── formatResult(label, value, unit)
├── isValidNumber(value)
└── isCloseToZero(value, tolerance)
```

## Data Flow Example: Calculating Thevenin's Theorem

```
1. User Action: Navigate to Theorems → Thevenin
   ┌──────────────────────────────────────────────┐
   │ MenuEngine.selectMenu()                      │
   │   theoremSelected == 1                       │
   │   → startCalculation(CALC_THEVENIN)          │
   │   → currentScreen = SCREEN_INPUT             │
   └──────────────────────────────────────────────┘

2. Input Phase: Collect 3 values
   ┌──────────────────────────────────────────────┐
   │ StateEngine.handleInput()                    │
   │   label = inputLabels[0] = "Enter Rth (Ohm)"│
   │   value = getFloatInput(label)               │
   │   → processCalculationInput(value)           │
   │     inputValues[0] = Rth                     │
   │     inputCount++ → still need 2 more         │
   └──────────────────────────────────────────────┘
   
   (Repeats for Vth and RL)

3. Calculation Phase: All inputs received
   ┌──────────────────────────────────────────────┐
   │ calculations.calc_thevenin()                 │
   │   Rth = inputValues[0]                       │
   │   Vth = inputValues[1]                       │
   │   RL  = inputValues[2]                       │
   │   IL  = Vth / (Rth + RL)                     │
   │   → drawResultBox("IL", IL, "A")             │
   └──────────────────────────────────────────────┘

4. Display Phase: Show result
   ┌──────────────────────────────────────────────┐
   │ DisplayUI.drawResultBox()                    │
   │   Header: "RESULT"                           │
   │   Label: "IL"                                │
   │   Value: "2.50 A" (formatted)                │
   │   → delay(3000)                              │
   │   → currentScreen = SCREEN_MENU              │
   └──────────────────────────────────────────────┘

5. Return to Menu
   ┌──────────────────────────────────────────────┐
   │ StateEngine: currentScreen = SCREEN_MENU     │
   │   → handleMenu()                             │
   │   → showCurrentMenu()                        │
   │   (User can select another calculation)      │
   └──────────────────────────────────────────────┘
```

## State Machine Diagram

```
                    ┌─────────────┐
                    │   BOOT      │
                    │ Splash/Load │
                    └──────┬──────┘
                           │
                           ▼
                    ┌─────────────┐
         ┌─────────▶│ SCREEN_MENU │◀──────────┐
         │          │  Navigate   │           │
         │          │  8/2/#/*    │           │
         │          └──────┬──────┘           │
         │                 │                  │
         │          [User selects calc]       │
         │                 │                  │
         │                 ▼                  │
         │          ┌─────────────┐           │
         │    ┌────▶│SCREEN_INPUT │───┐       │
         │    │     │ Enter value │   │       │
         │    │     │   0-9,.,#   │   │       │
         │    │     └─────────────┘   │       │
         │    │                       │       │
         │    └─[Need more inputs]────┘       │
         │                                    │
         │         [All inputs collected]     │
         │                │                   │
         │                ▼                   │
         │         ┌─────────────┐            │
         │         │   CALC_XXX  │            │
         │         │  Compute    │            │
         │         └──────┬──────┘            │
         │                │                   │
         │                ▼                   │
         │         ┌─────────────┐            │
         │         │SCREEN_RESULT│            │
         │         │ Show result │────────────┘
         │         └─────────────┘
         │
         │         ┌─────────────┐
         └────────│SCREEN_MESSAGE│
                  │Choice/Prompt │
                  │   8/2/#/*    │
                  └─────────────┘
```

## Key Design Patterns

### 1. **State Machine Pattern**
- Single `currentScreen` variable controls flow
- Each state has dedicated handler function
- Clean transitions between states

### 2. **Strategy Pattern**
- `CalculationID` enum identifies which calculation
- `startCalculation()` initializes strategy
- `processCalculationInput()` delegates to appropriate calc function

### 3. **Model-View-Controller (MVC)**
- **Model**: calculations.ino (business logic)
- **View**: DisplayUI.ino (presentation)
- **Controller**: StateEngine.ino (coordination)

### 4. **Separation of Concerns**
- Hardware abstraction (InputManager)
- Business logic isolation (CalculationEngine)
- UI rendering separation (DisplayUI)
- State management centralization (StateEngine)

## Memory Architecture

```
Global Variables (Shared State)
├── currentScreen (StateEngine)
├── currentMenu (MenuEngine)
├── currentCalculation (CalculationEngine)
├── calculationStep (CalculationEngine)
├── inputValues[10] (CalculationEngine)
├── inputLabels[10] (CalculationEngine)
└── u8g2 (OLED object)

Local Variables (Function Scope)
├── inputBuffer (InputEngine)
├── eq_res (calculations.ino)
├── total_sum (calculations.ino)
├── num_inputs (calculations.ino)
└── inputs_received (calculations.ino)
```

## Hardware Pin Configuration

```
ESP32 Pin Mapping:
├── I2C (OLED)
│   ├── SDA: GPIO 21
│   └── SCL: GPIO 22
│
└── Keypad (4×3 Matrix)
    ├── Rows: GPIO 33, 19, 18, 26
    └── Cols: GPIO 25, 32, 27
```

## Compilation Dependencies

```
Required Libraries:
├── Wire.h (I2C communication)
├── U8g2lib.h (OLED graphics)
└── Keypad.h (matrix keypad)

Install via Arduino Library Manager:
- U8g2 by oliver
- Keypad by Mark Stanley, Alexander Brevig
```

---

This modular architecture provides:
- ✅ **Maintainability**: Each module has single responsibility
- ✅ **Scalability**: Easy to add new calculations
- ✅ **Testability**: Functions are isolated and testable
- ✅ **Readability**: Clear separation and naming
- ✅ **Reusability**: Utilities shared across calculations
