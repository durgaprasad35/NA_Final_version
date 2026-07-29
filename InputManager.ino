/*****************************************************************
 *                 INPUT MANAGER
 *        Network Analysis Calculator V2.0
 *****************************************************************/

bool inputInitialized = false;

/*****************************************************************
 * Initialize Input System
 *****************************************************************/
void initKeypad()
{
    inputInitialized = true;

    // Reserved for future initialization
}

/*****************************************************************
 * Read One Key
 *****************************************************************/
char readKey()
{
    char key = 0;

    while (key == 0)
    {
        key = keypad.getKey();
    }

    return key;
}