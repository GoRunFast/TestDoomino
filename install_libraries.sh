#!/bin/bash

echo "Arduino RPG Game - Library Installation Script"
echo "=============================================="

echo "This script provides instructions for installing required libraries."
echo "Please run these commands in your Arduino IDE Library Manager:"
echo ""

echo "1. Open Arduino IDE"
echo "2. Go to Sketch -> Include Library -> Manage Libraries..."
echo "3. Install the following libraries:"
echo ""
echo "   - Adafruit SSD1306"
echo "   - Adafruit GFX Library"
echo ""

echo "Alternatively, if you're using Arduino CLI, you can run:"
echo "arduino-cli lib install 'Adafruit SSD1306'"
echo "arduino-cli lib install 'Adafruit GFX Library'"
echo ""

echo "After installing these libraries, you can upload the RPG_Game.ino sketch to your Arduino Uno."