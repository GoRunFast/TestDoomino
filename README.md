# Mortal Kombat 1 for Arduino Uno

A simplified implementation of Mortal Kombat 1 for the Arduino Uno platform with OLED display, button controls, and buzzer sound effects.

## Features

- 4 playable characters: Subzero, Scorpion, Liu Kang, and Raiden
- 6-button control scheme: UP, DOWN, BACK, FORWARD, PUNCH, KICK
- OLED display (0.96 inch I2C SSD1306) for graphics
- Buzzer for sound effects and background music
- 2 game modes: Player vs Player and Player vs Computer (simple AI)
- Health bars and win tracking

## Hardware Requirements

- Arduino Uno
- 0.96 inch I2C SSD1306 OLED display
- 6 push buttons
- 1 buzzer
- Breadboard and jumper wires
- Resistors for buttons (10kΩ pull-up resistors)

## Wiring Diagram

### OLED Display (SSD1306)
- VCC → 5V
- GND → GND
- SDA → A4
- SCL → A5

### Buttons
- UP Button → Pin 2
- DOWN Button → Pin 3
- BACK Button → Pin 4
- FORWARD Button → Pin 5
- PUNCH Button → Pin 6
- KICK Button → Pin 7

### Buzzer
- Positive → Pin 8
- Negative → GND

## Controls

### Menu Navigation
- FORWARD/BACK: Select game mode
- PUNCH: Confirm selection

### Character Selection
- UP/DOWN: Select character for Player 1
- FORWARD/BACK: Select character for Player 2 (in PVP mode)
- PUNCH/KICK: Confirm character selection

### Gameplay
- UP: Jump
- DOWN: Crouch
- BACK: Walk backward / Block (when holding attack)
- FORWARD: Walk forward
- PUNCH: Punch attack
- KICK: Kick attack
- BACK + PUNCH/KICK: Block

## Game Modes

### Player vs Player (PVP)
Both players use the same controls on the same Arduino. Player 2 uses the same buttons but with different combinations in the current implementation.

### Player vs Computer (PVC)
Player 1 controls their character while the computer controls Player 2 with a simple AI.

## Installation

1. Install the required libraries in Arduino IDE:
   - Adafruit SSD1306
   - Adafruit GFX Library

2. Connect the hardware according to the wiring diagram

3. Upload the `MortalKombat1.ino` file to your Arduino Uno

4. Power on and enjoy the game!

## Game Mechanics

- Each character starts with 100 health
- Punch attacks deal 10 damage
- Kick attacks deal 15 damage
- Blocking reduces damage taken
- Characters have cooldowns after attacks
- First player to reduce opponent's health to zero wins the round
- Wins are tracked across rounds

## Code Structure

The code is organized into several main sections:

- **Setup**: Initializes display, buttons, and buzzer
- **Main Loop**: Handles frame rate control and game state updates
- **Input Handling**: Reads button states
- **Game State Management**: Handles menu, character selection, gameplay, and game over states
- **Rendering**: Draws the game to the OLED display
- **Sound Functions**: Plays sound effects through the buzzer

## Memory Considerations

Due to Arduino Uno's limited memory, this implementation uses simplified graphics. In a full implementation, you would need to optimize sprite data and potentially use external memory if needed.

## Possible Enhancements

- Add more detailed character sprites
- Implement special moves for each character
- Add background music
- Improve AI difficulty
- Add more game modes (tournaments, etc.)
- Implement more complex fighting mechanics