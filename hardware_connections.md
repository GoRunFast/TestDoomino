# Hardware Connections for Mortal Combat 1 Arduino Game

This document provides detailed information about connecting the hardware components for the Mortal Combat 1 game.

## Components List

- 1x Arduino Uno
- 1x 0.96" I2C White OLED Display SSD1306 (4-pin)
- 1x Buzzer/Piezo speaker
- 8x Push buttons ( tactile switches)
- 8x 10kΩ resistors (for buttons)
- Jumper wires (male-to-male and male-to-female)
- Breadboard (recommended for prototyping)

## OLED Display Connections

The 0.96" OLED display has 4 pins, usually in this order (from left to right when looking at the pins):
1. VCC
2. GND
3. SCL
4. SDA

| OLED Pin | Arduino Pin | Color (Typical) |
|----------|-------------|-----------------|
| VCC      | 5V          | Red             |
| GND      | GND         | Black           |
| SCL      | A5          | Blue            |
| SDA      | A4          | Yellow          |

## Buzzer Connections

| Buzzer Pin | Arduino Pin | Notes |
|------------|-------------|-------|
| Positive   | Digital Pin 8 | Through 100Ω resistor recommended |
| Negative   | GND           | Common ground |

## Button Connections (Pull-up Configuration)

### Player 1 Controls:
- Punch: Pin 2
- Kick: Pin 3
- Up: Pin 4
- Down: Pin 5

### Player 2 Controls:
- Punch: Pin 6
- Kick: Pin 7
- Up: Pin 9
- Down: Pin 10

### Wiring Diagram for Each Button:

For each button, connect:
1. One side of the button to the Arduino digital pin
2. The same side of the button to 5V through a 10kΩ resistor (pull-up)
3. The other side of the button to GND
4. Arduino pin configured as INPUT_PULLUP in the code

```
5V ----[10kΩ]----[Button]---- GND
                 |
                 → Arduino Pin (configured as INPUT_PULLUP)
```

## Complete Wiring Table

| Component      | Arduino Pin | Connection Details |
|----------------|-------------|--------------------|
| OLED VCC       | 5V          | Power supply |
| OLED GND       | GND         | Common ground |
| OLED SCL       | A5          | I2C clock |
| OLED SDA       | A4          | I2C data |
| Buzzer +       | 8           | Signal pin |
| Buzzer -       | GND         | Common ground |
| P1 Punch       | 2           | Button to GND |
| P1 Kick        | 3           | Button to GND |
| P1 Up          | 4           | Button to GND |
| P1 Down        | 5           | Button to GND |
| P2 Punch       | 6           | Button to GND |
| P2 Kick        | 7           | Button to GND |
| P2 Up          | 9           | Button to GND |
| P2 Down        | 10          | Button to GND |

## Breadboard Layout Suggestion

```
Breadboard Top View (from left to right):

[ Arduino Uno ]
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |

Left Side:
- OLED display connections
- Buzzer connections

Right Side:
- Buttons with pull-up resistors
- Ground and power rails
```

## Power Requirements

- Operating Voltage: 5V
- Current consumption: Approximately 20-50mA (depending on display content)
- The Arduino Uno can supply sufficient power for this project

## Notes

1. The OLED display uses I2C communication, which only requires 2 pins (SCL and SDA)
2. The pull-up resistors for buttons can be omitted if using the internal pull-up resistors in the Arduino code
3. The buzzer should be rated for 5V operation
4. For better stability, use a separate power supply for the Arduino if connecting additional components
5. Make sure all components share a common ground with the Arduino