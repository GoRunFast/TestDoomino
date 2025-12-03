# Mortal Combat 1 - Arduino Fighting Game

A simplified fighting game inspired by Mortal Kombat 1, designed to run on Arduino Uno with an OLED display and buzzer.

## Hardware Requirements

- Arduino Uno
- 0.96" I2C White OLED Display SSD1306 (4-pin)
- Buzzer/Piezo speaker
- 8 Push buttons (4 for each player)
- Jumper wires
- Breadboard (optional)

## Wiring Diagram

### OLED Display Connections:
- VCC → 5V
- GND → GND
- SCL → A5
- SDA → A4

### Buzzer Connections:
- Positive → Pin 8
- Negative → GND

### Player 1 Button Connections:
- Punch → Pin 2
- Kick → Pin 3
- Up → Pin 4
- Down → Pin 5

### Player 2 Button Connections:
- Punch → Pin 6
- Kick → Pin 7
- Up → Pin 9
- Down → Pin 10

## Game Features

- Two-player fighting game
- Punch and kick attacks
- Jumping mechanics
- Health bars for both players
- Sound effects for actions
- Win/lose conditions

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

## Game Mechanics

- Each player starts with 100 health points
- Punch attacks deal 15 damage
- Kick attacks deal 20 damage
- Players can jump to avoid attacks
- Players can crouch to lower their profile
- First player to reduce opponent's health to zero wins

## Required Libraries

Before uploading the code, you need to install the following libraries in the Arduino IDE:

1. Adafruit SSD1306
2. Adafruit GFX Library

To install:
1. Open Arduino IDE
2. Go to Sketch → Include Library → Manage Libraries
3. Search for and install:
   - "Adafruit SSD1306" by Adafruit
   - "Adafruit GFX Library" by Adafruit

## How to Play

1. Connect all hardware components as per the wiring diagram
2. Install required libraries in Arduino IDE
3. Upload the code to your Arduino Uno
4. Power on the system
5. Press either Player 1 or Player 2 Punch button to start the game
6. The game will begin with both players at full health
7. Use your controls to attack and avoid your opponent's attacks
8. Reduce your opponent's health to zero to win

## Game Screen Elements

- Top-left: Player 1 health bar
- Top-right: Player 2 health bar
- Bottom: Arena floor line
- Characters: Simple stick figures representing each player
- Attack effects: Visual indicators when punching or kicking

## Customization

You can modify the following game parameters in the code:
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

## Code Structure

The code is organized into several key functions:
- `setup()`: Initializes hardware components and starts the game
- `loop()`: Main game loop handling input, updates, and rendering
- `handleInput()`: Processes button presses from both players
- `updateGame()`: Updates character positions and game state
- `renderGame()`: Draws the current game state to the OLED display
- `drawCharacter()`: Draws a character with appropriate animation
- `playSound()`: Plays tones on the buzzer for sound effects