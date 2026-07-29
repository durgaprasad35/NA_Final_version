# Network Analysis Calculator

### Embedded Engineering Learning System using ESP32, OLED Display, and Matrix Keypad

## Overview

The Network Analysis Calculator is an embedded educational tool designed to simplify the learning and application of electrical network analysis concepts. The system combines theoretical electrical engineering principles with real-time computation, allowing users to perform network calculations directly on a portable hardware platform without requiring a computer or internet connection.

Built around the ESP32 microcontroller, OLED display, and matrix keypad, the calculator provides an interactive menu-driven interface capable of solving fundamental electrical network problems encountered in engineering education, laboratory environments, and technical training programs.

---

# Problem Statement

Electrical network analysis forms the foundation of electrical and electronics engineering. Students often struggle to understand abstract concepts such as:

* Thevenin's Theorem
* Norton's Theorem
* Superposition Theorem
* Kirchhoff's Current Law (KCL)
* Kirchhoff's Voltage Law (KVL)
* Equivalent Resistance Calculations
* AC Reactance and Impedance Analysis
* Resonance Conditions

Traditional learning methods rely heavily on manual calculations, calculators, textbooks, and simulation software. This often creates a gap between theoretical understanding and practical implementation.

The Network Analysis Calculator addresses this challenge by providing an embedded platform that allows users to interact with electrical concepts and instantly observe computational results.

---

# Project Objectives

The primary objectives of this project are:

* Simplify complex network calculations.
* Improve conceptual understanding of circuit analysis.
* Provide a low-cost educational tool.
* Bridge the gap between theory and practical implementation.
* Encourage self-learning and experimentation.
* Create a portable engineering calculator dedicated to network analysis.

---

# Key Features

## Network Theorems

The system supports:

### Equivalent Resistance

* Series networks
* Parallel networks
* Mixed combinations

### Thevenin's Theorem

Calculates:

* Equivalent resistance (Rth)
* Load current
* Load analysis

### Norton's Theorem

Calculates:

* Norton current
* Equivalent resistance
* Load current

### Maximum Power Transfer Theorem

Verifies whether:

RL = Rth

and determines if maximum power transfer conditions are satisfied.

### Superposition Theorem

Calculates total current contribution from multiple independent sources.

---

## Circuit Laws

### Kirchhoff's Current Law (KCL)

Verifies:

Sum of Incoming Currents = Sum of Outgoing Currents

### Kirchhoff's Voltage Law (KVL)

Verifies:

Sum of Voltage Rises = Sum of Voltage Drops

---

## Inductor and Capacitor Analysis

### Equivalent Inductance

* Series combination
* Parallel combination

### Equivalent Capacitance

* Series combination
* Parallel combination

---

## AC Circuit Analysis

### Inductive Reactance

XL = 2πfL

### Capacitive Reactance

XC = 1 / (2πfC)

### Impedance Calculation

Z = √(R² + (XL − XC)²)

### Resonant Frequency

f₀ = 1 / (2π√LC)

---

# Hardware Components

| Component             | Purpose         |
| --------------------- | --------------- |
| ESP32                 | Main controller |
| OLED Display (128×64) | User interface  |
| 4×3 Matrix Keypad     | User input      |
| Breadboard            | Prototyping     |
| Jumper Wires          | Connections     |
| USB Power Supply      | Power source    |

---

# Software Architecture

The project follows a modular architecture for maintainability and scalability.

### Modules

#### Main Controller

* setup()
* loop()

#### Menu Engine

Handles:

* Menu navigation
* Selection logic
* User interaction

#### Display Engine

Handles:

* OLED rendering
* Headers
* Footers
* Message boxes

#### Input Engine

Handles:

* Numeric input
* Keypad reading
* Validation

#### State Engine

Controls:

* Menu State
* Input State
* Result State
* Message State

#### Calculation Engine

Performs:

* Theorem calculations
* Law verification
* AC/DC analysis

---

# User Workflow

1. System starts.
2. OLED displays main menu.
3. User navigates using keypad.
4. Desired theorem or analysis option is selected.
5. System requests required parameters.
6. User enters values.
7. Calculator performs computation.
8. Results are displayed on OLED.
9. User returns to menu and performs another calculation.

This loop continues indefinitely, providing a seamless interactive experience.

---

# Educational Impact

The Network Analysis Calculator transforms passive learning into active learning.

Students can:

* Experiment with different circuit values.
* Observe immediate results.
* Verify theoretical calculations.
* Understand relationships between electrical parameters.
* Strengthen problem-solving skills.

The system acts as a portable laboratory assistant, helping learners visualize and validate electrical engineering concepts in real time.

---

# Societal Impact

The significance of this project extends beyond classroom learning.

### Accessible Engineering Education

Many institutions lack access to expensive simulation software and laboratory infrastructure. This system offers an affordable alternative that can be deployed in schools, colleges, and training centers.

### Skill Development

The calculator encourages practical engineering thinking by allowing users to apply theoretical concepts in a real-world embedded environment.

### Low-Cost Learning Tool

The hardware cost is minimal compared to commercial engineering tools, making technical education more accessible.

### Digital Learning Support

The project aligns with modern educational goals by integrating:

* Embedded Systems
* Electronics
* Programming
* Human Machine Interaction

into a single learning platform.

### Future Workforce Preparation

By exposing students to real-time computation, hardware design, and engineering analysis, the system helps prepare future engineers for industry and research applications.

---

# Future Enhancements

Future versions may include:

* Complex Number Calculations
* Phasor Analysis
* RLC Circuit Solver
* Graphical Waveform Display
* Wireless Connectivity
* Mobile App Integration
* Data Logging
* Cloud-Based Learning Platform
* AI-Based Circuit Assistance

---

# Conclusion

The Network Analysis Calculator is more than a calculator. It serves as an educational companion that makes electrical network analysis interactive, accessible, and practical. By integrating engineering theory with embedded technology, the system helps learners develop a deeper understanding of circuit behavior while promoting affordable and hands-on technical education.

The project demonstrates how embedded systems can be leveraged to transform traditional engineering education into a more engaging and application-oriented learning experience.
