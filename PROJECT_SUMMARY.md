# Mortal Kombat 1 for Arduino Uno - Project Summary

## Overview
This project implements a simplified version of Mortal Kombat 1 for the Arduino Uno platform. It features character-based fighting gameplay with 4 iconic characters, 6-button controls, OLED display graphics, and buzzer sound effects.

## Files Included

### 1. MortalKombat1.ino
The main Arduino sketch containing all game logic, including:
- Menu navigation and character selection
- Game state management
- Input handling for 6 buttons
- Character movement and combat mechanics
- OLED display rendering
- Sound effects via buzzer
- Two game modes (PvP and PvC)

### 2. README.md
Comprehensive documentation with:
- Feature list
- Hardware requirements
- Wiring instructions
- Control scheme
- Installation guide
- Code structure explanation

### 3. install_libraries.sh
Shell script to automatically install required Arduino libraries:
- Adafruit SSD1306
- Adafruit GFX Library

### 4. schematic.txt
Detailed wiring diagram and schematic for hardware connections

## Game Features Implemented

### Characters
- Subzero
- Scorpion
- Liu Kang
- Raiden

### Controls
- UP (Jump)
- DOWN (Crouch)
- BACK (Walk backward and Block)
- FORWARD (Walk forward)
- PUNCH (Attack)
- KICK (Attack)

### Game Modes
- Player vs Player (PvP)
- Player vs Computer (PvC) with simple AI

### Visual Elements
- Health bars
- Character sprites (simplified for memory constraints)
- Game state displays
- Win tracking

### Audio Elements
- Hit sound effects
- Game over sound
- (Placeholder for future background music)

## Technical Implementation

### Memory Management
- Optimized for Arduino Uno's limited memory
- Simplified sprites to conserve space
- Efficient state management

### Frame Rate Control
- Consistent 30 FPS performance
- Smooth animation and gameplay

### Input Handling
- Debounced button inputs
- Multiple simultaneous button detection
- State-based controls

## Hardware Requirements
- Arduino Uno
- 0.96" I2C SSD1306 OLED display
- 6 push buttons
- 1 passive buzzer
- Breadboard and jumper wires
- 6 10kΩ resistors

## Installation and Setup

1. Install required libraries using the provided script
2. Wire the hardware according to the schematic
3. Upload the sketch to Arduino Uno
4. Power on and enjoy the game

## Future Enhancements

Potential improvements for future versions:
- More detailed character sprites
- Special moves for each character
- Background music
- Enhanced AI
- Tournament mode
- More complex fighting mechanics
- Additional characters