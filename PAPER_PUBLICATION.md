# Network Analysis Calculator: An Embedded Educational Tool for Electrical Engineering Learning

## Publication-Ready Project Summary

This document provides a paper-oriented summary of the Network Analysis Calculator project for academic publication. It consolidates the project background, motivation, system design, implementation, results, and significance in a format suitable for conference or journal submission.

---

## 1. Title

Network Analysis Calculator: An Embedded Educational Tool for Electrical Engineering Learning

---

## 2. Abstract

Electrical network analysis is a fundamental topic in electrical and electronics engineering education. However, students often face challenges in understanding abstract circuit concepts due to the need for manual computation, limited laboratory resources, and the lack of accessible practical tools. This paper presents the design and implementation of a low-cost, portable embedded calculator that performs electrical network analysis using an ESP32 microcontroller, an OLED display, and a matrix keypad. The proposed system supports key topics such as equivalent resistance, Thevenin’s theorem, Norton’s theorem, maximum power transfer, superposition, Kirchhoff’s laws, inductor and capacitor equivalent calculations, and AC analysis including reactance, impedance, and resonance. The device provides an interactive, menu-driven interface that allows users to enter circuit parameters directly through the keypad and view results instantly on the display. The project demonstrates the practical integration of embedded systems, human-machine interaction, and electrical engineering education. The results show that the system is a useful and affordable educational tool for enhancing conceptual learning and promoting hands-on engagement in engineering classrooms and laboratories.

---

## 3. Keywords

Embedded systems; ESP32; OLED display; matrix keypad; electrical engineering education; network analysis; circuit theory; interactive calculator; low-cost educational tool.

---

## 4. Introduction

Electrical network analysis is one of the core foundations of electrical and electronics engineering. Concepts such as equivalent resistance, Thevenin’s theorem, Norton’s theorem, Kirchhoff’s laws, and AC network behavior are essential for both academic learning and professional practice. However, teaching and learning these topics often rely on manual calculation, textbook examples, and simulation software, which can create a gap between theoretical understanding and practical application.

The rapid development of embedded systems and low-cost electronics has created new opportunities for educational technology. Microcontroller-based learning devices can bring theoretical concepts into tangible hardware applications, allowing students to interact with engineering principles in a more engaging and intuitive way. This project addresses that need by developing a compact embedded calculator specifically designed for network analysis.

The proposed system is built around the ESP32 microcontroller and a 128x64 OLED display, integrated with a matrix keypad. It offers a user-friendly interface through which students can select different analysis modes, enter numerical values, and obtain results immediately. The project demonstrates how embedded systems can be used not only for automation and control but also for educational support in engineering domains.

---

## 5. Problem Statement

Traditional approaches to teaching network analysis often depend on manual calculations and static examples. These methods can be time-consuming and may not provide immediate feedback to learners. In many educational settings, access to specialized simulation software and laboratory equipment is limited due to cost and availability. As a result, students may struggle to connect theoretical formulas with practical circuit behavior.

There is a need for a low-cost, portable, and interactive learning aid that can support theoretical understanding and real-time computation in an accessible form. The proposed calculator addresses this problem by bringing circuit analysis into a compact embedded platform that can be operated independently without a computer or internet connection.

---

## 6. Objectives of the Project

The main objectives of this project are:

- To design and implement an embedded calculator for electrical network analysis.
- To provide an interactive tool for solving common circuit analysis problems.
- To improve conceptual learning through real-time computation and visual output.
- To create a low-cost educational device suitable for classrooms and laboratories.
- To demonstrate the practical application of embedded systems in engineering education.

---

## 7. Motivation and Significance

The motivation for this project arises from the need for more accessible and practical educational tools in electrical engineering. Many students benefit from hands-on interaction, yet conventional learning environments often lack the resources to provide such experiences. An embedded calculator offers a simple yet effective approach to bridging that gap.

The significance of the project lies in its ability to combine theory, computation, and hardware interaction in a single device. It can enhance student engagement, support self-learning, and provide an additional avenue for understanding key electrical engineering concepts.

---

## 8. System Overview

The Network Analysis Calculator is a portable embedded system designed to perform circuit-related calculations interactively. The core hardware components include:

- ESP32 microcontroller as the central processing unit.
- 128x64 OLED display for visual output.
- 4x3 matrix keypad for user input.
- Breadboard and jumper wires for hardware prototyping.
- USB power supply for operation.

The software system is organized around a modular architecture that separates user interface, state management, input handling, calculations, and display rendering. This modular design improves maintainability and allows future expansion of functionality.

---

## 9. Hardware Design

### 9.1 Hardware Components

The hardware platform is built around the ESP32 development board. The ESP32 provides sufficient processing capability, memory, and peripheral support for handling keypad input, displaying information on the OLED screen, and performing numerical calculations in real time.

The OLED display is used to present menus, prompts, and results. The keypad provides a simple and reliable input mechanism for number entry and menu navigation. The system is designed to run standalone without requiring a desktop computer or serial monitor interaction.

### 9.2 Hardware Configuration

The device uses standard I2C communication for the OLED display, with the ESP32 configured for the appropriate SDA and SCL pins. The keypad is connected through the ESP32 GPIO pins and is scanned using the Arduino Keypad library.

---

## 10. Software Architecture and Methodology

The software architecture of the project is based on a state-machine-driven design that organizes the device into distinct operational modes. The system transitions across menu, input, result, and message states depending on user interaction.

### 10.1 Major Software Modules

The system consists of the following modules:

- Main entry point: handles hardware initialization and the main execution loop.
- State engine: manages screen states and transitions.
- Menu engine: handles menu navigation and selection logic.
- Input engine: accepts numeric values from the keypad.
- Display engine: renders headers, messages, menus, and calculation results on the OLED screen.
- Calculation engine: implements circuit and network formulas.
- Utilities module: provides helper functions for numeric operations and formatting.

### 10.2 State Machine Design

The device operates using a state-driven control flow:

- Menu state for navigation.
- Input state for collecting numerical values.
- Result state for displaying computed outputs.
- Message state for prompts and choice-based operations.

This state-machine organization improves clarity, reduces logic complexity, and supports modular development.

---

## 11. Functional Capabilities

The calculator supports a wide range of circuit analysis operations, as described below.

### 11.1 Equivalent Resistance

The device can compute equivalent resistance for series and parallel combinations. The implemented formulas include:

- Series: $R_{eq} = R_1 + R_2 + \dots + R_n$
- Parallel: $\frac{1}{R_{eq}} = \frac{1}{R_1} + \frac{1}{R_2} + \dots + \frac{1}{R_n}$

The system also supports multi-step equivalent resistance calculation through interactive keypad prompts.

### 11.2 Thevenin’s Theorem

The system calculates the load current using:

- $I_L = \frac{V_{th}}{R_{th} + R_L}$

### 11.3 Norton’s Theorem

The system calculates Norton current and load current using the following relationships:

- $I_n = \frac{V_{th}}{R_n}$
- $I_L = I_n \times \frac{R_n}{R_n + R_L}$

### 11.4 Maximum Power Transfer Theorem

The system evaluates whether maximum power transfer conditions are satisfied by comparing the load resistance with the Thevenin resistance:

- $R_L = R_{th}$

### 11.5 Superposition Theorem

The device supports the analysis of multiple independent sources by summing their individual current contributions.

### 11.6 Kirchhoff’s Laws

The calculator implements:

- Kirchhoff’s Current Law (KCL): current conservation at a node.
- Kirchhoff’s Voltage Law (KVL): voltage conservation around a loop.

### 11.7 Inductor and Capacitor Equivalent Calculations

The system supports equivalent inductance and capacitance for series and parallel combinations, using appropriate formulas for each component type.

### 11.8 AC Analysis

The project also includes support for AC quantities:

- Inductive reactance: $X_L = 2\pi f L$
- Capacitive reactance: $X_C = \frac{1}{2\pi f C}$
- Impedance: $Z = \sqrt{R^2 + (X_L - X_C)^2}$
- Resonant frequency: $f_0 = \frac{1}{2\pi\sqrt{LC}}$

---

## 12. Implementation Details

The implementation follows a modular and maintainable software structure. The main software files include:

- NetworkAnalysisCalculator.ino: main entry point and hardware initialization.
- StateEngine.ino: manages application states and transitions.
- MenuEngine.ino: controls the menu system and selection logic.
- InputEngine.ino: handles keypad-based numeric entry.
- DisplayUI.ino: formats and renders text and graphical interface on the OLED display.
- calculations.ino: contains the core circuit analysis functions.
- CalculationEngine.h: defines the calculation identifiers and function prototypes.
- Utilities.ino: provides helper functions for math and formatting.

The keypad input system accepts digits, decimal points, backspace, and confirmation input. The display engine renders headers, menus, prompts, and results clearly on the OLED screen. The system uses an intuitive button-based interface that does not require a serial monitor for regular operation.

---

## 13. Results and Discussion

The completed system demonstrates the feasibility of using embedded hardware for educational circuit analysis. The implementation successfully integrates several common network analysis operations into a portable and interactive device. The OLED display provides clear output, while the keypad allows direct and simple user interaction.

The project offers several benefits:

- Low-cost hardware implementation.
- Standalone operation without a computer.
- Immediate computational feedback.
- Improved conceptual interaction with electrical engineering topics.
- Modular and expandable software design.

The system is particularly relevant for educational settings where affordability and accessibility are important. It provides students with a practical example of how embedded systems can support technical learning in a real-world context.

---

## 14. Advantages of the Proposed System

The proposed calculator offers several technical and educational advantages:

- It is portable and compact.
- It is inexpensive compared to commercial simulation tools.
- It enables real-time interaction with circuit equations.
- It supports multiple circuit analysis functions in one device.
- It can be used in classrooms, laboratories, and self-learning environments.

---

## 15. Challenges and Limitations

Although the system is functional and effective, some limitations remain. The current implementation is designed primarily for educational use and does not yet include advanced features such as persistent memory, graphical waveform visualization, or complex circuit simulation. The display is also limited by the size of the OLED screen, which constrains the amount of information that can be shown at once.

Despite these limitations, the system provides a strong foundation for future expansion and refinement.

---

## 16. Future Work

Potential future enhancements include:

- Adding support for more advanced circuit analysis topics.
- Implementing data storage for previous calculations.
- Expanding the menu system with additional formulas and units.
- Improving the user interface for better display readability.
- Integrating wireless communication for data transfer.
- Adding graph-based visualization for circuit behavior.

---

## 17. Conclusion

This paper presents the design and development of a portable embedded calculator for electrical network analysis. The proposed system combines an ESP32 microcontroller, OLED display, and keypad to create an affordable, interactive educational tool. It successfully supports several important circuit analysis topics and demonstrates the practical value of embedded systems in engineering education. The project contributes to the growing field of educational electronics by offering a compact and accessible platform for learning and experimentation.

---

## 18. Suggested Publication Notes

This project is well suited for publication in the following types of venues:

- Embedded systems and electronics education conferences.
- Engineering education journals.
- Microcontroller and IoT-based educational technology papers.
- Student project and applied engineering innovation publications.

To strengthen the paper further, the following additions may be helpful:

- Include hardware photographs and schematic diagrams.
- Include a table of calculation results for sample test cases.
- Add screenshots of the OLED interface.
- Provide a comparison with traditional manual methods or existing calculator tools.
- Include a performance evaluation section with sample input-output results.

---

## 19. Optional Short Version for Submission Summary

The Network Analysis Calculator is an embedded educational device built around the ESP32 microcontroller, OLED display, and matrix keypad. It provides an interactive platform for solving fundamental electrical network analysis problems such as equivalent resistance, Thevenin and Norton theorems, Kirchhoff’s laws, maximum power transfer, and AC analysis. The system is designed to be portable, low-cost, and easy to use, making it suitable for engineering education and practical learning. Its modular software architecture and state-machine design highlight the integration of embedded systems, user-interface design, and electrical engineering concepts in a single educational tool.

---

## 20. Placeholder Information for Final Paper Draft

To complete the publication-ready version, the following details should be filled in by the author:

- Author name(s)
- Institution name
- Department or faculty
- Email address
- Date of submission
- Conference or journal name
- Corresponding author details
- Figure captions and image files
- Sample test results and screenshots

---

## 21. Suggested Figure/Section List for the Paper

- Figure 1: Block diagram of the system architecture
- Figure 2: Hardware setup with ESP32, OLED, and keypad
- Figure 3: User interface flow for the main menu and calculation options
- Figure 4: Example result screen for equivalent resistance or Thevenin calculation
- Figure 5: State machine diagram of the software operation

---

## 22. Final Note

This document can be used as the foundation for a full paper, conference abstract, technical report, or project thesis chapter. It captures the essential technical and educational value of the Network Analysis Calculator while remaining aligned with the scope of the implemented project.
