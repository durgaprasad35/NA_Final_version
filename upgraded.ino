#include <Wire.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

// -------- GLOBAL VARIABLES --------
float r1, r2, voltage, RL;
String option;

// -------- DISPLAY FUNCTION --------
void displayMessage(String l1, String l2) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(0, 20, l1.c_str());
  u8g2.drawStr(0, 40, l2.c_str());
  u8g2.sendBuffer();
}

// -------- INPUT FUNCTIONS --------
float readNumber(String msg) {
  displayMessage(msg, "");
  Serial.println(msg);

  while (Serial.available()) Serial.read();
  while (Serial.available() == 0);

  String input = Serial.readStringUntil('\n');
  input.trim();
  return input.toFloat();
}

String readText(String msg, bool showOLED = true) {
  if (showOLED) displayMessage(msg, "");
  Serial.println(msg);

  while (Serial.available()) Serial.read();
  while (Serial.available() == 0);

  String input = Serial.readStringUntil('\n');
  input.trim();
  return input;
}

// -------- BASIC FUNCTIONS --------
float series(float a, float b) { return a + b; }

float parallel(float a, float b) {
  if ((a + b) == 0) return 0;
  return (a * b) / (a + b);
}

// -------- EQUIVALENT RESISTANCE --------
float equivalent_resistance() {

  float eq_res = readNumber("Enter R1:");

  while (true) {

    displayMessage("1:Series", "2:Parallel");
    String choice = readText("Choose:");

    float r = readNumber("Enter next R:");

    if (choice == "1") {
      eq_res = series(eq_res, r);
    } else if (choice == "2") {
      eq_res = parallel(eq_res, r);
    } else {
      displayMessage("Invalid", "Choice");
      delay(1500);
      continue;
    }

    char buf[30];
    sprintf(buf, "R=%.2f", eq_res);
    displayMessage("Updated:", buf);

    String cont = readText("Add more? yes/no");
    if (cont != "yes") break;
  }

  char finalBuf[30];
  sprintf(finalBuf, "Final=%.2f", eq_res);
  displayMessage("Final R:", finalBuf);
  delay(3000);

  return eq_res;
}

// -------- THEVENIN --------
void thevenin_theorem() {

  displayMessage("Thevenin", "Mode");
  delay(1500);

  float Rth = equivalent_resistance();

  float Vth = readNumber("Enter Vth:");
  RL = readNumber("Enter RL:");

  float IL = Vth / (Rth + RL);

  char buf[30];
  sprintf(buf, "IL=%.2fA", IL);
  displayMessage("Load Current:", buf);
  delay(3000);
}

// -------- NORTON --------
void norton_theorem() {

  displayMessage("Norton", "Mode");
  delay(1500);

  float Rn = equivalent_resistance();

  float Vth = readNumber("Enter Vth:");
  RL = readNumber("Enter RL:");

  float In = Vth / Rn;
  float IL = In * (Rn / (Rn + RL));

  char buf[30];
  sprintf(buf, "IL=%.2fA", IL);
  displayMessage("Load Current:", buf);
  delay(3000);
}

// -------- MAX POWER --------
void max_power_theorem() {

  displayMessage("Max Power", "Mode");
  delay(1500);

  voltage = readNumber("Enter Voltage:");

  r1 = readNumber("Enter R1:");
  r2 = readNumber("Enter R2:");

  float Vth = voltage * (r2 / (r1 + r2));

  float Rth = equivalent_resistance();

  RL = readNumber("Enter RL:");

  float IL = Vth / (Rth + RL);

  char buf1[30];
  sprintf(buf1, "IL=%.2f", IL);
  displayMessage("Load Current:", buf1);
  delay(2000);

  if (abs(Rth - RL) < 0.01) {
    displayMessage("Max Power", "Verified");
  } else {
    displayMessage("Not Max", "Condition");
  }

  delay(3000);
}

// -------- SUPERPOSITION --------
void superposition_theorem() {

  displayMessage("Superposition", "Mode");
  delay(1500);

  int n = (int)readNumber("No Sources:");
  int r_count = (int)readNumber("No Resistors:");

  float total_resistance = 0;

  for (int i = 0; i < r_count; i++) {
    char msg[20];
    sprintf(msg, "Enter R%d:", i + 1);
    float r = readNumber(msg);
    total_resistance += r;
  }

  float total_current = 0;

  for (int i = 0; i < n; i++) {
    char msg[20];
    sprintf(msg, "Enter V%d:", i + 1);
    float v = readNumber(msg);

    float current = v / total_resistance;
    total_current += current;

    char buf[30];
    sprintf(buf, "I%d=%.2fA", i + 1, current);
    displayMessage("Contribution:", buf);
    delay(2000);
  }

  char finalBuf[30];
  sprintf(finalBuf, "Total I=%.2f", total_current);
  displayMessage("Final Current:", finalBuf);
  delay(3000);
}

// -------- KCL --------
void kcl_law() {
  displayMessage("KCL", "Mode");
  delay(1500);

  int n = (int)readNumber("No Currents:");
  float total = 0;

  for (int i = 0; i < n; i++) {
    char msg[20];
    sprintf(msg, "Enter I%d:", i + 1);
    total += readNumber(msg);
  }

  char buf[30];
  sprintf(buf, "Sum I=%.2f", total);
  displayMessage("Total Current:", buf);
  delay(3000);
}

// -------- KVL --------
void kvl_law() {
  displayMessage("KVL", "Mode");
  delay(1500);

  int n = (int)readNumber("No Voltages:");
  float total = 0;

  for (int i = 0; i < n; i++) {
    char msg[20];
    sprintf(msg, "Enter V%d:", i + 1);
    total += readNumber(msg);
  }

  char buf[30];
  sprintf(buf, "Sum V=%.2f", total);

  if (abs(total) < 0.01)
    displayMessage("KVL Verified", buf);
  else
    displayMessage("Not Verified", buf);

  delay(3000);
}

// -------- INDUCTOR --------
void inductor_equivalent() {

  displayMessage("Inductor", "Equivalent");
  delay(1500);

  float eq = readNumber("Enter L1:");

  while (true) {

    displayMessage("1:Series", "2:Parallel");
    String choice = readText("Choose:");

    float L = readNumber("Enter next L:");

    if (choice == "1") eq = eq + L;
    else if (choice == "2") eq = (eq + L == 0) ? 0 : (eq * L) / (eq + L);
    else {
      displayMessage("Invalid", "Choice");
      delay(1500);
      continue;
    }

    char buf[30];
    sprintf(buf, "L=%.2f", eq);
    displayMessage("Updated:", buf);

    String cont = readText("Add more? yes/no");
    if (cont != "yes") break;
  }

  char finalBuf[30];
  sprintf(finalBuf, "Final=%.2fH", eq);
  displayMessage("Leq:", finalBuf);
  delay(3000);
}

// -------- CAPACITOR --------
void capacitor_equivalent() {

  displayMessage("Capacitor", "Equivalent");
  delay(1500);

  float eq = readNumber("Enter C1:");

  while (true) {

    displayMessage("1:Series", "2:Parallel");
    String choice = readText("Choose:");

    float C = readNumber("Enter next C:");

    if (choice == "1") eq = (eq + C == 0) ? 0 : (eq * C) / (eq + C);
    else if (choice == "2") eq = eq + C;
    else {
      displayMessage("Invalid", "Choice");
      delay(1500);
      continue;
    }

    char buf[30];
    sprintf(buf, "C=%.2f", eq);
    displayMessage("Updated:", buf);

    String cont = readText("Add more? yes/no");
    if (cont != "yes") break;
  }

  char finalBuf[30];
  sprintf(finalBuf, "Final=%.2fF", eq);
  displayMessage("Ceq:", finalBuf);
  delay(3000);
} 

void inductive_reactance() {
  float Frequency = readNumber("Frequency:");
  float Inductance = readNumber("Inductance:");
  float XL = 2 * 3.1416 * Frequency * Inductance;

  char buf[30];
  sprintf(buf, "XL=%.2f", XL);
  displayMessage("Result:", buf);
  delay(3000);
}

void capacitive_reactance() {
  float Frequency = readNumber("Frequency:");
  float Capacitance = readNumber("Capacitance:");
  float XC = 1 / (2 * 3.1416 * Frequency * Capacitance);

  char buf[30];
  sprintf(buf, "XC=%.2f", XC);
  displayMessage("Result:", buf);
  delay(3000);
}

void impedance_calc() {
  float R = readNumber("R:");
  float XL = readNumber("XL:");
  float XC = readNumber("XC:");

  float Z = sqrt(R * R + (XL - XC) * (XL - XC));

  char buf[30];
  sprintf(buf, "Z=%.2f", Z);
  displayMessage("Result:", buf);
  delay(3000);
}

void resonance_calc() {
  float L = readNumber("L:");
  float C = readNumber("C:");
  float f0 = 1 / (2 * 3.1416 * sqrt(L * C));

  char buf[30];
  sprintf(buf, "f0=%.2f", f0);
  displayMessage("Result:", buf);
  delay(3000);
}


// -------- LC MENU --------
void lcMenu() {

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);

  u8g2.drawStr(0, 20, "1: Inductor");
  u8g2.drawStr(0, 40, "2: Capacitor");

  u8g2.sendBuffer();

  String choice = readText("Choose:", false);

  if (choice == "1") inductor_equivalent();
  else if (choice == "2") capacitor_equivalent();
  else {
    displayMessage("Invalid", "Choice");
    delay(2000);
  }
}

// -------- THEOREMS MENU --------
void theoremsMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);

  u8g2.drawStr(0, 12, "THEOREMS");
  u8g2.drawStr(0, 22, "1: Eq Resist");
  u8g2.drawStr(0, 32, "2: Thevenin");
  u8g2.drawStr(0, 42, "3: Norton");
  u8g2.drawStr(0, 52, "4: Max Power");
  u8g2.drawStr(0, 62, "5: Superpos");

  u8g2.sendBuffer();

  String choice = readText("Choose:", false);

  if (choice == "1") equivalent_resistance();
  else if (choice == "2") thevenin_theorem();
  else if (choice == "3") norton_theorem();
  else if (choice == "4") max_power_theorem();
  else if (choice == "5") superposition_theorem();
  else {
    displayMessage("Invalid", "Choice");
    delay(2000);
  }
}

// -------- LAWS MENU --------
void lawsMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);

  u8g2.drawStr(0, 20, "1: KCL");
  u8g2.drawStr(0, 40, "2: KVL");

  u8g2.sendBuffer();

  String choice = readText("Choose:", false);

  if (choice == "1") kcl_law();
  else if (choice == "2") kvl_law();
  else {
    displayMessage("Invalid", "Choice");
    delay(2000);
  }
} 

void acMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);

  u8g2.drawStr(0,20,"1:XL");
  u8g2.drawStr(0,30,"2:XC");
  u8g2.drawStr(0,40,"3:Impedence");
  u8g2.drawStr(0,50,"4:Res");

  u8g2.sendBuffer();

  String c = readText("Choose:", false);

  if(c=="1") inductive_reactance();
  else if(c=="2") capacitive_reactance();
  else if(c=="3") impedance_calc();
  else if(c=="4") resonance_calc();
}

// -------- MAIN MENU --------
void mainMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);

  u8g2.drawStr(0, 20, "1: Theorems");
  u8g2.drawStr(0, 40, "2: Laws");
  u8g2.drawStr(0, 60, "3: LC Equiv"); 
  u8g2.drawStr(0,50,"4:AC Analysis");


  u8g2.sendBuffer();
}

// -------- SETUP --------
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  u8g2.begin();

  displayMessage("CALCULATOR", "STARTED");
  delay(2000);
}

// -------- LOOP --------
void loop() {

  mainMenu();

  option = readText("Select:", false);

  if (option == "1") {
    theoremsMenu();
  }
  else if (option == "2") {
    lawsMenu();
  }
  else if (option == "3") {
    lcMenu();
  } 
  else if (option == "4") {
    acMenu();
  }
  else {
    displayMessage("Invalid", "Option");
    delay(2000);
  }

  String cont = readText("Continue? yes/no");

  if (cont != "yes") {
    displayMessage("Goodbye!", "Circuit Closed");
    while (true);
  }
}