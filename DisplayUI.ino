 


/*****************************************************************
 *                    DISPLAY / UI ENGINE
 *      Network Analysis Calculator Version 2.0
 *****************************************************************/ 


// #define SCREEN_W 128
// #define SCREEN_H 64

// String currentTitle = "";
bool screenNeedsRedraw = true; 

/*****************************************************************
 * Initialize OLED
 *****************************************************************/
void initDisplay()
{
    u8g2.begin();

    u8g2.enableUTF8Print();

    u8g2.clearBuffer();
    u8g2.sendBuffer();
}

/******************** DRAW FRAME **************************/
void drawFrame()
{
    u8g2.drawRFrame(0, 0, 128, 64, 3);
}

/******************** DRAW HEADER *************************/
void drawHeader(const char* title)
{
    u8g2.setDrawColor(1);

    u8g2.drawBox(0, 0, 128, 14);

    u8g2.setDrawColor(0);
    u8g2.setFont(u8g2_font_6x12_tf);

    int w = u8g2.getStrWidth(title);

    u8g2.drawStr((128 - w) / 2, 11, title);

    u8g2.setDrawColor(1);
}

void drawCompactHeader(const char* title)
{
    beginScreen();
    drawHeader(title);
}


void drawHeader(String title)
{
    drawHeader(title.c_str());
}

/******************** DRAW FOOTER *************************/
void drawFooter(String left, String right)
{
    u8g2.drawHLine(0, 50, 128);

    u8g2.setFont(u8g2_font_5x8_tf);

    u8g2.drawStr(3, 58, left.c_str());

    int w = u8g2.getStrWidth(right.c_str());

    u8g2.drawStr(125 - w, 58, right.c_str());
}

/******************** CENTERED TEXT ***********************/
void drawCenteredText(String text, int y)
{
    int w = u8g2.getStrWidth(text.c_str());

    u8g2.drawStr((128 - w) / 2, y, text.c_str());
}

/******************** CLEAR PAGE **************************/
void beginScreen()
{
    u8g2.clearBuffer();

    drawFrame();
}

void endScreen()
{
    u8g2.sendBuffer();
}

/******************** MESSAGE BOX *************************/
void drawMessageBox(String title, String msg)
{
    beginScreen();

    drawHeader(title);

    u8g2.setFont(u8g2_font_6x12_tf);

    drawCenteredText(msg, 34);

    drawFooter("* Back", "# OK");

    endScreen();
}

/******************** RESULT BOX **************************/
void drawResultBox(String title,
                   String label,
                   String value,
                   String unit)
{
    beginScreen();

    drawHeader(title);

    u8g2.setFont(u8g2_font_6x12_tf);

    u8g2.drawStr(8, 26, label.c_str());

    u8g2.setFont(u8g2_font_logisoso20_tf);

    String txt = value + " " + unit;

    int w = u8g2.getStrWidth(txt.c_str());

    u8g2.drawStr((128 - w) / 2, 50, txt.c_str());

    endScreen();
}

// Overloaded version for calculations (label, float value, unit)
void drawResultBox(String label, float value, String unit)
{
    beginScreen();

    drawHeader("RESULT");

    u8g2.setFont(u8g2_font_6x12_tf);

    u8g2.drawStr(8, 26, label.c_str());

    u8g2.setFont(u8g2_font_logisoso20_tf);

    char buffer[32];
    dtostrf(value, 0, 2, buffer);
    String txt = String(buffer) + " " + unit;

    int w = u8g2.getStrWidth(txt.c_str());

    u8g2.drawStr((128 - w) / 2, 50, txt.c_str());

    endScreen();
} 

void splashScreen()
{
    beginScreen();

    drawHeader("NETWORK ANALYSIS");

    u8g2.setFont(u8g2_font_logisoso16_tf);

    drawCenteredText("CALCULATOR",34);

    u8g2.setFont(u8g2_font_5x8_tf);

    drawCenteredText("Version 2.0",48);

    endScreen();

    delay(1500);
} 

void loadingAnimation()
{
    beginScreen();

    drawHeader("LOADING");

    u8g2.drawFrame(18,32,92,10);

    for(int i=0;i<=88;i+=4)
    {
        u8g2.drawBox(20,34,i,6);

        u8g2.sendBuffer();

        delay(40);
    }

    delay(300);
} 

void selfTest()
{
    beginScreen();

    drawHeader("SYSTEM CHECK");

    u8g2.setFont(u8g2_font_6x12_tf);

    u8g2.drawStr(8,22,"OLED");

    u8g2.drawStr(85,22,"OK");

    u8g2.drawStr(8,34,"KEYPAD");

    u8g2.drawStr(85,34,"OK");

    u8g2.drawStr(8,46,"MEMORY");

    u8g2.drawStr(85,46,"OK");

    drawFooter("System","Ready");

    endScreen();

    delay(1200);
} 

void waitScreen(String msg)
{
    beginScreen();

    drawHeader("PLEASE WAIT");

    u8g2.setFont(u8g2_font_6x12_tf);

    drawCenteredText(msg,34);

    endScreen();
} 

void errorScreen(String msg)
{
    beginScreen();

    drawHeader("ERROR");

    u8g2.setFont(u8g2_font_6x12_tf);

    drawCenteredText(msg,34);

    drawFooter("* Back","");

    endScreen();
} 

void successScreen(String msg)
{
    beginScreen();

    drawHeader("SUCCESS");

    u8g2.setFont(u8g2_font_6x12_tf);

    drawCenteredText(msg,34);

    drawFooter("","# OK");

    endScreen();
}