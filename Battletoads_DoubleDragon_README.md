# Battletoads & Double Dragon - Arduino Uno Game

A beat 'em up video game inspired by Battletoads & Double Dragon, designed for Arduino Uno with OLED display and buzzer sound effects.

## Hardware Requirements

- Arduino Uno
- 0.96-inch I2C SSD1306 OLED display (4-pin: VCC, GND, SDA, SCL)
- Piezo buzzer
- 6 push buttons for controls:
  - UP button (connected to pin 2 with pull-up resistor)
  - DOWN button (connected to pin 3 with pull-up resistor)
  - LEFT button (connected to pin 4 with pull-up resistor)
  - RIGHT button (connected to pin 5 with pull-up resistor)
  - PUNCH button (connected to pin 6 with pull-up resistor)
  - KICK button (connected to pin 7 with pull-up resistor)
  - Buzzer connected to pin 8

## Wiring Connections

### OLED Display:
- VCC → 5V
- GND → GND
- SDA → A4 (analog pin 4)
- SCL → A5 (analog pin 5)

### Buttons:
- Each button connects one side to the designated digital pin and the other side to GND
- Internal pull-up resistors are enabled in software

### Buzzer:
- Positive leg → Digital pin 8
- Negative leg → GND

## Game Features

- **Character Selection**: Choose between two characters (RASH or SLASH)
- **6-button Controls**:
  - UP: Jump
  - DOWN: Crouch
  - LEFT: Move backward
  - RIGHT: Move forward
  - PUNCH: Attack with punch
  - KICK: Attack with kick
- **Sprite-based Graphics**: Characters and attacks rendered as simple rectangles
- **Sound Effects**: Different tones for various game events
- **Enemy AI**: Computer-controlled enemies that approach and attack the player
- **Scoring System**: Points for defeating enemies and performing attacks

## How to Play

1. Upload the code to your Arduino Uno
2. At the character selection screen, use LEFT/RIGHT buttons to choose your character
3. Press PUNCH to start the game
4. Defeat enemies by punching or kicking them
5. Avoid getting hit by enemies to preserve health
6. Game ends when player health reaches zero

## Controls During Gameplay

- UP: Make the character jump over enemies
- DOWN: Make the character crouch to avoid high attacks
- LEFT/RIGHT: Move the character horizontally
- PUNCH: Quick punch attack (moderate damage)
- KICK: Stronger kick attack (higher damage but slower)

## Code Structure

The game is organized into several key components:

- **Game States**: Menu, Character Selection, Gameplay, Game Over
- **Player Structure**: Tracks position, health, movement state, and attacks
- **Enemy Structure**: Tracks position, health, AI state for each enemy
- **Input Handling**: Processes button presses for all controls
- **Game Logic**: Updates positions, handles collisions, manages enemy AI
- **Rendering**: Draws all game elements to the OLED display
- **Audio System**: Generates sound effects using the buzzer

## Libraries Required

- Adafruit_GFX.h
- Adafruit_SSD1306.h
- Wire.h
- SPI.h

Make sure to install the Adafruit SSD1306 and GFX libraries through the Arduino IDE Library Manager before uploading.

## Customization

You can customize the game by modifying:
- Player/enemy sizes (PLAYER_WIDTH, PLAYER_HEIGHT, ENEMY_WIDTH, ENEMY_HEIGHT)
- Game speed (adjust the delay in the main loop)
- Difficulty (modify enemy spawn rates and health values)
- Sound frequencies in the playSound() function
- Starting health values and attack damage