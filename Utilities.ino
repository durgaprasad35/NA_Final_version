/*****************************************************************
 * Utilities
 *---------------------------------------------------------------
 * Helper functions for calculations
 *****************************************************************/

//============================
// Basic Math Functions
//============================

float series(float a, float b)
{
    return a + b;
}

float parallel(float a, float b)
{
    if ((a + b) == 0)
        return 0;
    return (a * b) / (a + b);
}

//============================
// String Formatting
//============================

String formatFloat(float value, int decimals)
{
    char buffer[32];
    dtostrf(value, 0, decimals, buffer);
    return String(buffer);
}

String formatResult(String label, float value, String unit)
{
    return label + ": " + formatFloat(value, 2) + unit;
}

//============================
// Validation
//============================

bool isValidNumber(float value)
{
    return !isnan(value) && !isinf(value);
}

bool isCloseToZero(float value, float tolerance = 0.01)
{
    return abs(value) < tolerance;
}
