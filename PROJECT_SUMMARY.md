# Mortal Combat 1 - Arduino Fighting Game Project Summary

## Project Overview
A simplified fighting game inspired by Mortal Kombat 1, designed to run on Arduino Uno with an OLED display and buzzer. The game features two players with basic fighting mechanics including punching, kicking, and jumping.

## Hardware Components
- Arduino Uno
- 0.96" I2C White OLED Display SSD1306 (4-pin)
- Buzzer/Piezo speaker
- 8 Push buttons (4 for each player)
- 8 10kΩ resistors (for buttons)
- Jumper wires
- Breadboard (optional)

## Software Components
- Main Arduino sketch: `MortalCombat1_Arduino.ino`
- Required libraries: Adafruit SSD1306 and Adafruit GFX Library

## Key Features
1. Two-player fighting game
2. Punch and kick attacks with different damage values
3. Jumping mechanics
4. Health bars for both players
5. Sound effects for actions
6. Win/lose conditions
7. Visual feedback for attacks
8. Simple character animations

## Game Mechanics
- Each player starts with 100 health points
- Punch attacks deal 15 damage
- Kick attacks deal 20 damage
- Players can jump to avoid attacks
- Players can crouch to lower their profile
- First player to reduce opponent's health to zero wins

## Controls
### Player 1:
- Punch: Button on Pin 2
- Kick: Button on Pin 3
- Jump: Button on Pin 4
- Crouch: Button on Pin 5

### Player 2:
- Punch: Button on Pin 6
- Kick: Button on Pin 7
- Jump: Button on Pin 9
- Crouch: Button on Pin 10

## Wiring
### OLED Display:
- VCC → 5V
- GND → GND
- SCL → A5
- SDA → A4

### Buzzer:
- Positive → Pin 8
- Negative → GND

### Buttons:
- All buttons connected with pull-up resistors to 5V, other side to GND
- Arduino pins configured as INPUT_PULLUP

## Required Libraries Installation
1. Adafruit SSD1306
2. Adafruit GFX Library

Install via Arduino IDE Library Manager or manually from Adafruit GitHub repositories.

## Code Structure
- `setup()`: Initializes hardware and starts the game
- `loop()`: Main game loop handling input, updates, and rendering
- `handleInput()`: Processes button presses from both players
- `updateGame()`: Updates character positions and game state
- `renderGame()`: Draws the current game state to the OLED display
- `drawCharacter()`: Draws a character with appropriate animation
- `playSound()`: Plays tones on the buzzer for sound effects

## File Structure
- `MortalCombat1_Arduino.ino`: Main Arduino sketch
- `README.md`: General project documentation
- `install_libraries.md`: Library installation guide
- `hardware_connections.md`: Detailed hardware connection guide
- `schematic.txt`: Text-based wiring schematic
- `PROJECT_SUMMARY.md`: This file

## Customization Options
- MAX_HEALTH: Starting health for each player
- PUNCH_DAMAGE: Damage dealt by punch attacks
- KICK_DAMAGE: Damage dealt by kick attacks
- JUMP_HEIGHT: Height of character jumps
- Frame rate: Adjust the delay in the main loop

## Troubleshooting
- If display doesn't work: Check I2C connections and ensure correct pins (A4/A5)
- If buttons don't respond: Verify button connections and pull-up resistors
- If no sound: Check buzzer connections and pin assignment
- If characters don't appear: Ensure display library is correctly installed

## Possible Enhancements
1. Add special moves or combos
2. Implement different character types with unique abilities
3. Add background music
4. Create AI opponent mode
5. Add visual effects for special attacks
6. Implement round-based gameplay
7. Add a simple menu system
8. Include character selection screen

This project provides a fun and educational introduction to game development on Arduino, with opportunities for expansion and customization.