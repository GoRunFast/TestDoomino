# Installing Required Libraries for Mortal Combat 1 Arduino Game

This guide provides detailed instructions for installing the necessary libraries to run the Mortal Combat 1 game on Arduino Uno.

## Required Libraries

The game requires two libraries:
1. Adafruit SSD1306
2. Adafruit GFX Library

## Method 1: Using Arduino IDE Library Manager (Recommended)

1. Open the Arduino IDE
2. Click on "Sketch" in the menu bar
3. Select "Include Library" → "Manage Libraries..."
4. In the Library Manager window, search for "Adafruit SSD1306" in the search box
5. Find the library by Adafruit and click on it
6. Click the "Install" button to install the latest version
7. Repeat steps 4-6 for "Adafruit GFX Library"
8. Wait for both installations to complete
9. Close the Library Manager

## Method 2: Manual Installation

### For Windows:
1. Download the libraries as ZIP files from the Adafruit GitHub repositories:
   - Adafruit SSD1306: https://github.com/adafruit/Adafruit_SSD1306
   - Adafruit GFX Library: https://github.com/adafruit/Adafruit-GFX-Library
2. Extract the ZIP files to a temporary location
3. Rename the extracted folders to remove any version numbers (e.g., "Adafruit_SSD1306" instead of "Adafruit_SSD1306-master")
4. Navigate to your Arduino libraries folder (usually Documents/Arduino/libraries/)
5. Copy the extracted folders to the libraries folder
6. Restart the Arduino IDE

### For Mac/Linux:
1. Open a terminal
2. Navigate to your Arduino libraries directory:
   ```bash
   cd ~/Documents/Arduino/libraries/
   ```
3. Clone the repositories:
   ```bash
   git clone https://github.com/adafruit/Adafruit_SSD1306.git
   git clone https://github.com/adafruit/Adafruit-GFX-Library.git
   ```
4. Restart the Arduino IDE

## Verification

After installing the libraries:

1. Open the Arduino IDE
2. Go to File → Examples
3. You should see "Adafruit SSD1306" and "Adafruit GFX Library" in the examples list
4. Open File → Examples → Adafruit SSD1306 → ssd1306_128x64_i2c
5. If the example opens without errors, the libraries are installed correctly

## Troubleshooting Library Installation

If you encounter issues:

1. **Compilation errors**: Make sure both libraries are installed (Adafruit SSD1306 requires Adafruit GFX)
2. **Library not found**: Restart the Arduino IDE after installation
3. **Multiple versions**: Remove any old versions of the libraries from your libraries folder
4. **Permission issues**: Make sure you have write access to the Arduino libraries folder

## Additional Dependencies

The Adafruit SSD1306 library also requires:
- Adafruit GFX Library (should be installed automatically when using Library Manager)
- Wire.h library (built into Arduino IDE, no installation needed)

## Updating Libraries

To update libraries:
1. Open Library Manager (Sketch → Include Library → Manage Libraries...)
2. Libraries with updates available will show "Update" instead of "Installed"
3. Click "Update" for each library that needs updating

Once you have successfully installed these libraries, you can proceed to upload the Mortal Combat 1 game code to your Arduino Uno.