#include "InputEngine.h"

String inputBuffer = "";

float getFloatInput(const char *title, const char *unit)
{
    inputBuffer = "";

    while (true)
    {
        // Draw Screen
        beginScreen();

        drawHeader(title);

        u8g2.setFont(u8g2_font_logisoso20_tf);
        u8g2.drawStr(5,40,inputBuffer.c_str());

        drawFooter("* Del", "# OK");

        endScreen();

        // Wait for key
        char key = readKey();
        if (key != NO_KEY)
        {
            Serial.print("Key: ");
            Serial.println(key);
        }

        if(key == NO_KEY)
            continue;

        //--------------------------------
        // Numbers
        //--------------------------------
        if(key >= '0' && key <= '9')
        {
            if(inputBuffer.length() < 12)
                inputBuffer += key;
        }

        //--------------------------------
        // Decimal
        //--------------------------------
        else if(key == '.')
        {
            if(inputBuffer.indexOf('.') == -1)
                inputBuffer += '.';
        }

        //--------------------------------
        // Delete
        //--------------------------------
        else if(key == '*')
        {
            if(inputBuffer.length() > 0)
                inputBuffer.remove(inputBuffer.length()-1);
        }

        //--------------------------------
        // OK
        //--------------------------------
        else if(key == '#')
        {
            if(inputBuffer.length() > 0)
                return inputBuffer.toFloat();
        }
    }
}