#!/bin/bash

echo "Installing required Arduino libraries for Mortal Kombat 1..."

# Check if arduino-cli is installed
if ! command -v arduino-cli &> /dev/null; then
    echo "arduino-cli is not installed. Please install Arduino CLI first."
    echo "Visit: https://arduino.github.io/arduino-cli/latest/installation/"
    exit 1
fi

echo "Updating library index..."
arduino-cli lib update-index

echo "Installing Adafruit SSD1306 library..."
arduino-cli lib install "Adafruit SSD1306"

echo "Installing Adafruit GFX Library..."
arduino-cli lib install "Adafruit GFX Library"

echo "Installation complete!"
echo "You can now upload the MortalKombat1.ino sketch to your Arduino Uno."