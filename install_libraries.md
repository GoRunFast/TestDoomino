# Arduino Library Installation Guide

To run the Battletoads & Double Dragon game, you need to install the following libraries in your Arduino IDE:

## Required Libraries

1. **Adafruit GFX Library** - Graphics library for drawing primitives
2. **Adafruit SSD1306 Library** - SSD1306 OLED display driver

## Installation Steps

### Method 1: Through Arduino IDE Library Manager (Recommended)

1. Open Arduino IDE
2. Go to `Sketch` → `Include Library` → `Manage Libraries...`
3. In the Library Manager, search for and install:
   - "Adafruit GFX Library" by Adafruit
   - "Adafruit SSD1306" by Adafruit
4. Close the Library Manager
5. Restart Arduino IDE

### Method 2: Manual Installation

1. Download the libraries as .zip files:
   - Adafruit GFX Library: https://github.com/adafruit/Adafruit-GFX-Library
   - Adafruit SSD1306: https://github.com/adafruit/Adafruit-SSD1306

2. In Arduino IDE, go to `Sketch` → `Include Library` → `Add .ZIP Library...`
3. Select and add each downloaded .zip file
4. Restart Arduino IDE

## Verify Installation

To verify that the libraries are properly installed:

1. Open Arduino IDE
2. Go to `File` → `Examples`
3. You should see "Adafruit SSD1306" in the examples list
4. Open one of the examples to confirm the libraries work correctly

## Troubleshooting

If you encounter compilation errors:

1. Make sure all required libraries are installed
2. Check that you have the latest versions of the libraries
3. Verify that no conflicting libraries are installed
4. Restart the Arduino IDE after installing libraries

The game uses the following includes which should now work:
```cpp
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <SPI.h>
```