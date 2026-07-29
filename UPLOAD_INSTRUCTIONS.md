# Upload Instructions - Network Analysis Calculator V2.0

## Hardware Requirements

### Components Needed
- **ESP32 Development Board** (any variant)
- **OLED Display**: SH1106 or SSD1306, 128×64 pixels, I2C interface
- **4×3 Matrix Keypad** (telephone-style layout)
- **Jumper Wires**
- **Breadboard** (optional, for prototyping)
- **USB Cable** for ESP32 programming

### Wiring Connections

#### OLED Display (I2C)
```
OLED    →    ESP32
VCC     →    3.3V
GND     →    GND
SDA     →    GPIO 21
SCL     →    GPIO 22
```

#### 4×3 Matrix Keypad
```
Keypad Pin    →    ESP32 GPIO
Row 1         →    GPIO 33
Row 2         →    GPIO 19
Row 3         →    GPIO 18
Row 4         →    GPIO 26
Column 1      →    GPIO 25
Column 2      →    GPIO 32
Column 3      →    GPIO 27
```

#### Keypad Layout
```
┌───┬───┬───┐
│ 1 │ 2 │ 3 │
├───┼───┼───┤
│ 4 │ 5 │ 6 │
├───┼───┼───┤
│ 7 │ 8 │ 9 │
├───┼───┼───┤
│ * │ 0 │ # │
└───┴───┴───┘
```

## Software Setup

### Step 1: Install Arduino IDE
1. Download Arduino IDE from: https://www.arduino.cc/en/software
2. Install version 2.x or later (recommended)

### Step 2: Install ESP32 Board Support
1. Open Arduino IDE
2. Go to **File → Preferences**
3. In "Additional Boards Manager URLs", add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Click **OK**
5. Go to **Tools → Board → Boards Manager**
6. Search for "ESP32"
7. Install **"esp32 by Espressif Systems"**

### Step 3: Install Required Libraries
1. Go to **Sketch → Include Library → Manage Libraries**
2. Install the following:

#### U8g2 Library (for OLED)
- Search: **"U8g2"**
- Install: **"U8g2 by oliver"**
- Version: 2.35.x or later

#### Keypad Library
- Search: **"Keypad"**
- Install: **"Keypad by Mark Stanley, Alexander Brevig"**
- Version: 3.1.1 or later

## Upload Process

### Step 1: Open Project
1. Navigate to: `/Users/rishi/projects/NA_Final_version/`
2. Double-click **`NetworkAnalysisCalculator.ino`**
3. Arduino IDE will open with all .ino files as tabs

### Step 2: Configure Board Settings
1. Connect ESP32 to computer via USB
2. In Arduino IDE:
   - **Tools → Board → ESP32 Arduino → "ESP32 Dev Module"**
   - **Tools → Port → [Select your ESP32 port]**
     - Mac: `/dev/cu.usbserial-xxxxx` or `/dev/cu.SLAB_USBtoUART`
     - Windows: `COM3`, `COM4`, etc.
     - Linux: `/dev/ttyUSB0`

### Step 3: Board Configuration Details
```
Board: ESP32 Dev Module
Upload Speed: 921600
CPU Frequency: 240MHz (WiFi/BT)
Flash Frequency: 80MHz
Flash Mode: QIO
Flash Size: 4MB (32Mb)
Partition Scheme: Default 4MB with spiffs
Core Debug Level: None
PSRAM: Disabled
```

### Step 4: Verify Compilation
1. Click the **Verify** button (✓) or press `Ctrl+R` / `Cmd+R`
2. Wait for compilation to complete
3. Check for "Done compiling" message
4. Compilation should succeed with no errors

### Step 5: Upload to ESP32
1. Click the **Upload** button (→) or press `Ctrl+U` / `Cmd+U`
2. Wait for upload process:
   ```
   Connecting........____.....
   Writing at 0x00001000... (%)
   ```
3. When complete, you'll see:
   ```
   Hard resetting via RTS pin...
   ```

### Step 6: Verify Operation
1. ESP32 will auto-reset after upload
2. OLED should display:
   - **Splash Screen**: "NETWORK ANALYSIS CALCULATOR Version 2.0"
   - **Loading Animation**: Progress bar
   - **Self-Test Screen**: OLED ✓ KEYPAD ✓ MEMORY ✓
   - **Main Menu**: Theorems, Laws, DC Network, AC Network, Settings, About

## Testing the Calculator

### Navigation Keys
- **8**: Move Up
- **2**: Move Down
- **#**: Select / Confirm
- **\***: Back / Delete
- **0-9**: Numeric input
- **.**: Decimal point (during input)

### Test Sequence
1. **Navigate to Theorems**
   - Press **2** to move down (if needed)
   - Press **#** to select "Theorems"

2. **Select Equivalent Resistance**
   - Press **#** to select "Eq Resistance"

3. **Input Test Values**
   - Enter first resistance: **1**, **0**, **0**, **#** (100Ω)
   - Choice screen appears: "8=Series 2=Parallel"
   - Press **8** for series
   - Enter second resistance: **5**, **0**, **#** (50Ω)
   - Result shows: "Req: 150.00 Ohm"
   - Continue prompt: "8=Yes 2=No"
   - Press **2** to finish

4. **Test Another Calculation**
   - Press **\*** to return to Theorems menu
   - Press **\*** again to return to Main Menu
   - Navigate and test other calculations

## Troubleshooting

### Issue: "Port not found" or "Upload failed"
**Solution:**
1. Install CP210x USB driver (for most ESP32 boards)
   - Download from: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
2. Try different USB cable (some cables are power-only)
3. Press and hold **BOOT** button on ESP32 during upload

### Issue: "Compilation errors"
**Solution:**
1. Ensure all libraries are installed correctly
2. Restart Arduino IDE
3. Check that all .ino files are in the same folder
4. Verify ESP32 board support is up to date

### Issue: "OLED display not working"
**Solution:**
1. Check I2C wiring (SDA → GPIO 21, SCL → GPIO 22)
2. Verify OLED power (3.3V and GND)
3. If using SH1106, check line 4 in NetworkAnalysisCalculator.ino:
   ```cpp
   // For SH1106:
   U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);
   
   // For SSD1306:
   // U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
   ```
4. Run I2C scanner sketch to verify OLED address (usually 0x3C)

### Issue: "Keypad not responding"
**Solution:**
1. Verify all row/column pins are correctly connected
2. Check keypad orientation (pins at top)
3. Test keypad with multimeter in continuity mode
4. Open Serial Monitor at 115200 baud to see key press debug messages

### Issue: "Display shows gibberish"
**Solution:**
1. Wrong I2C address - try 0x3C or 0x3D
2. Check if display is SH1106 vs SSD1306 and update code accordingly
3. Verify 3.3V power (not 5V for some OLEDs)

## Serial Monitor Debugging

To view debug output:
1. After upload, open **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. You'll see:
   - Key press events: `Key: 8`, `Key: #`, etc.
   - Menu selections
   - Calculation steps
   - Input values

## Display Configuration

### If using SH1106 (default)
```cpp
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);
```

### If using SSD1306
Change line 28 in NetworkAnalysisCalculator.ino:
```cpp
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
```

## Power Requirements

- **ESP32**: 80-260mA (typical 150mA)
- **OLED**: 15-30mA
- **Total**: ~200mA @ 5V (can be powered via USB)

## Next Steps After Upload

1. ✅ Verify boot sequence completes successfully
2. ✅ Test navigation through all menus
3. ✅ Perform sample calculation in each category:
   - Theorems: Test Thevenin
   - Laws: Test KCL
   - DC Network: Test Inductor Eq
   - AC Network: Test Inductive XL
4. ✅ Verify all results display correctly
5. ✅ Test series/parallel choices in equivalent calculations
6. ✅ Confirm back button (*) works at all levels

## Support

If you encounter issues:
1. Check wiring against pin diagrams above
2. Verify all libraries are installed
3. Review Serial Monitor output for errors
4. Test with simple examples first (U8g2 test, Keypad test)
5. Ensure ESP32 board package is version 2.x or later

---

**Ready to Upload!** Follow the steps above to get your Network Analysis Calculator running on hardware.

*Last Updated: 2026-07-29*
