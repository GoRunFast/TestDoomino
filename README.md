# Arduino Third-Person RPG Game

A sprite-based RPG game designed for the Arduino Uno platform, featuring a 0.96-inch SSD1306 OLED display, buzzer audio, and 6-button controls.

## Features

- **Graphics**: Sprite-based rendering on SSD1306 OLED display
- **Controls**: 6 buttons for movement (up/down/left/right) and actions (attack/use)
- **Audio**: Sound effects and background music on buzzer
- **NPCs**: Simple AI for friendly and enemy characters
- **RPG Elements**: Health system, leveling up, experience points, inventory
- **Game World**: Interactive map with walls, items, and NPCs

## Hardware Requirements

- Arduino Uno
- 0.96-inch I2C SSD1306 OLED display (4-pin: VCC, GND, SDA, SCL)
- Passive buzzer
- 6 push buttons
- Resistors (10kΩ pull-up resistors for buttons)
- Breadboard and jumper wires

## Wiring Diagram

```
Arduino Uno Connections:
- OLED Display:
  * VCC → 5V
  * GND → GND
  * SDA → A4
  * SCL → A5

- Buzzer:
  * Positive → Pin 8
  * Negative → GND

- Buttons:
  * UP Button → Pin 2 (with pull-up resistor to 5V)
  * DOWN Button → Pin 3 (with pull-up resistor to 5V)
  * LEFT Button → Pin 4 (with pull-up resistor to 5V)
  * RIGHT Button → Pin 5 (with pull-up resistor to 5V)
  * ATTACK Button → Pin 6 (with pull-up resistor to 5V)
  * USE Button → Pin 7 (with pull-up resistor to 5V)
```

## Software Dependencies

Install these libraries through the Arduino IDE Library Manager:
- Adafruit SSD1306
- Adafruit GFX Library

## Game Controls

- **UP Button**: Move character forward
- **DOWN Button**: Move character backward
- **LEFT Button**: Turn character left
- **RIGHT Button**: Turn character right
- **ATTACK Button**: Attack nearby enemies
- **USE Button**: Interact with NPCs or pick up items

## Game Mechanics

- **Health System**: Player and NPCs have health points
- **Leveling**: Gain experience by defeating enemies
- **Inventory**: Collect items like health potions, weapons, and armor
- **NPC Interaction**: Talk to friendly NPCs to receive items
- **Combat**: Attack enemies in close proximity

## Installation

1. Install the required libraries in your Arduino IDE
2. Wire the hardware components according to the diagram above
3. Upload the RPG_Game.ino sketch to your Arduino Uno
4. Power on the system and enjoy the game!

## Game Elements

- **Player**: Represented by a 4x4 pixel sprite
- **Friendly NPCs**: Blue-colored sprites that give items when approached
- **Enemy NPCs**: Red-colored sprites that chase and attack the player
- **Items**: 2x2 pixel sprites representing health potions, weapons, and armor
- **Environment**: Walls that block movement and open areas to explore

## Memory Considerations

Due to Arduino Uno's limited memory, the game uses PROGMEM to store sprite data and keeps the world map relatively small. The implementation optimizes memory usage while maintaining core RPG functionality.

## Future Enhancements

- More complex NPC AI behaviors
- Larger game world with scrolling
- Additional items and equipment
- Quest system
- Saving/loading game state