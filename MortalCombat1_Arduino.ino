/*
 * Mortal Combat 1 - Arduino Fighting Game
 * 
 * Hardware Setup:
 * - 0.96" I2C White OLED Display SSD1306 (4-pin)
 * - Buzzer/Piezo speaker
 * - Control buttons for Player 1 and Player 2
 * 
 * Wiring:
 * OLED Display:
 * VCC -> 5V
 * GND -> GND
 * SCL -> A5 (or SCL pin)
 * SDA -> A4 (or SDA pin)
 * 
 * Buzzer:
 * Positive -> Pin 8
 * Negative -> GND
 * 
 * Player 1 Controls:
 * Punch -> Pin 2
 * Kick -> Pin 3
 * Up -> Pin 4
 * Down -> Pin 5
 * 
 * Player 2 Controls:
 * Punch -> Pin 6
 * Kick -> Pin 7
 * Up -> Pin 9
 * Down -> Pin 10
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SoftwareSerial.h>

// Display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Button pins
#define P1_PUNCH_PIN 2
#define P1_KICK_PIN 3
#define P1_UP_PIN 4
#define P1_DOWN_PIN 5

#define P2_PUNCH_PIN 6
#define P2_KICK_PIN 7
#define P2_UP_PIN 9
#define P2_DOWN_PIN 10

// Buzzer pin
#define BUZZER_PIN 8

// Game constants
#define MAX_HEALTH 100
#define PUNCH_DAMAGE 15
#define KICK_DAMAGE 20
#define JUMP_HEIGHT 10

// Character structure
struct Character {
  int x, y;           // Position
  int health;         // Health points
  bool facingRight;   // Direction character is facing
  int action;         // Current action (0=idle, 1=punch, 2=kick, 3=jump)
  int actionTimer;    // Timer for current action
  bool isJumping;     // Is character currently jumping
  int jumpHeight;     // Current jump height
  bool isAttacking;   // Is character currently attacking
};

// Game variables
Character player1 = {20, 40, MAX_HEALTH, true, 0, 0, false, 0, false};
Character player2 = {100, 40, MAX_HEALTH, false, 0, 0, false, 0, false};
bool gameRunning = true;
int winner = 0; // 0 = no winner, 1 = player 1 wins, 2 = player 2 wins

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // Initialize button pins
  pinMode(P1_PUNCH_PIN, INPUT_PULLUP);
  pinMode(P1_KICK_PIN, INPUT_PULLUP);
  pinMode(P1_UP_PIN, INPUT_PULLUP);
  pinMode(P1_DOWN_PIN, INPUT_PULLUP);
  
  pinMode(P2_PUNCH_PIN, INPUT_PULLUP);
  pinMode(P2_KICK_PIN, INPUT_PULLUP);
  pinMode(P2_UP_PIN, INPUT_PULLUP);
  pinMode(P2_DOWN_PIN, INPUT_PULLUP);
  
  // Initialize buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Show start screen
  drawStartScreen();
  
  // Wait for start
  while(digitalRead(P1_PUNCH_PIN) == HIGH && digitalRead(P2_PUNCH_PIN) == HIGH) {
    delay(10);
  }
  
  // Play start sound
  playSound(523, 200); // C5
  playSound(659, 200); // E5
  playSound(784, 400); // G5
}

void loop() {
  if(gameRunning) {
    handleInput();
    updateGame();
    renderGame();
    delay(50); // Frame rate control
  } else {
    // Game over screen
    drawGameOverScreen();
    delay(100);
  }
}

void handleInput() {
  // Player 1 input
  if(digitalRead(P1_PUNCH_PIN) == LOW && player1.action == 0) {
    player1.action = 1; // Punch
    player1.actionTimer = 10;
    player1.isAttacking = true;
    playSound(800, 100);
    
    // Check if punch hits opponent
    if(abs(player1.x - player2.x) < 30 && abs(player1.y - player2.y) < 20) {
      player2.health -= PUNCH_DAMAGE;
      playSound(400, 200); // Hit sound
    }
  }
  
  if(digitalRead(P1_KICK_PIN) == LOW && player1.action == 0) {
    player1.action = 2; // Kick
    player1.actionTimer = 15;
    player1.isAttacking = true;
    playSound(700, 150);
    
    // Check if kick hits opponent
    if(abs(player1.x - player2.x) < 30 && abs(player1.y - player2.y) < 20) {
      player2.health -= KICK_DAMAGE;
      playSound(400, 200); // Hit sound
    }
  }
  
  if(digitalRead(P1_UP_PIN) == LOW && !player1.isJumping) {
    player1.isJumping = true;
    player1.jumpHeight = JUMP_HEIGHT;
  }
  
  if(digitalRead(P1_DOWN_PIN) == LOW && player1.y < 45) {
    player1.y += 2; // Crouch (move down)
  }
  
  // Player 2 input
  if(digitalRead(P2_PUNCH_PIN) == LOW && player2.action == 0) {
    player2.action = 1; // Punch
    player2.actionTimer = 10;
    player2.isAttacking = true;
    playSound(800, 100);
    
    // Check if punch hits opponent
    if(abs(player2.x - player1.x) < 30 && abs(player2.y - player1.y) < 20) {
      player1.health -= PUNCH_DAMAGE;
      playSound(400, 200); // Hit sound
    }
  }
  
  if(digitalRead(P2_KICK_PIN) == LOW && player2.action == 0) {
    player2.action = 2; // Kick
    player2.actionTimer = 15;
    player2.isAttacking = true;
    playSound(700, 150);
    
    // Check if kick hits opponent
    if(abs(player2.x - player1.x) < 30 && abs(player2.y - player1.y) < 20) {
      player1.health -= KICK_DAMAGE;
      playSound(400, 200); // Hit sound
    }
  }
  
  if(digitalRead(P2_UP_PIN) == LOW && !player2.isJumping) {
    player2.isJumping = true;
    player2.jumpHeight = JUMP_HEIGHT;
  }
  
  if(digitalRead(P2_DOWN_PIN) == LOW && player2.y < 45) {
    player2.y += 2; // Crouch (move down)
  }
}

void updateGame() {
  // Update player 1 action timer
  if(player1.actionTimer > 0) {
    player1.actionTimer--;
    if(player1.actionTimer == 0) {
      player1.action = 0;
      player1.isAttacking = false;
    }
  }
  
  // Update player 2 action timer
  if(player2.actionTimer > 0) {
    player2.actionTimer--;
    if(player2.actionTimer == 0) {
      player2.action = 0;
      player2.isAttacking = false;
    }
  }
  
  // Update jumping for player 1
  if(player1.isJumping) {
    if(player1.jumpHeight > 0) {
      player1.y -= 1; // Going up
      player1.jumpHeight--;
    } else if(player1.y < 40) {
      player1.y += 1; // Coming down
    } else {
      player1.isJumping = false; // Landed
      player1.y = 40;
    }
  }
  
  // Update jumping for player 2
  if(player2.isJumping) {
    if(player2.jumpHeight > 0) {
      player2.y -= 1; // Going up
      player2.jumpHeight--;
    } else if(player2.y < 40) {
      player2.y += 1; // Coming down
    } else {
      player2.isJumping = false; // Landed
      player2.y = 40;
    }
  }
  
  // Check for winner
  if(player1.health <= 0) {
    gameRunning = false;
    winner = 2;
  } else if(player2.health <= 0) {
    gameRunning = false;
    winner = 1;
  }
}

void renderGame() {
  display.clearDisplay();
  
  // Draw arena floor
  display.drawLine(0, 55, 127, 55, SSD1306_WHITE);
  
  // Draw player 1
  drawCharacter(player1, 1);
  
  // Draw player 2
  drawCharacter(player2, 2);
  
  // Draw health bars
  drawHealthBar();
  
  // Draw action indicators if needed
  if(player1.isAttacking) {
    if(player1.action == 1) {
      // Draw punch effect for player 1
      int punchX = player1.facingRight ? player1.x + 15 : player1.x - 5;
      display.fillRect(punchX, player1.y + 5, 5, 3, SSD1306_WHITE);
    } else if(player1.action == 2) {
      // Draw kick effect for player 1
      int kickX = player1.facingRight ? player1.x + 15 : player1.x - 5;
      display.fillRect(kickX, player1.y + 10, 8, 3, SSD1306_WHITE);
    }
  }
  
  if(player2.isAttacking) {
    if(player2.action == 1) {
      // Draw punch effect for player 2
      int punchX = player2.facingRight ? player2.x + 15 : player2.x - 5;
      display.fillRect(punchX, player2.y + 5, 5, 3, SSD1306_WHITE);
    } else if(player2.action == 2) {
      // Draw kick effect for player 2
      int kickX = player2.facingRight ? player2.x + 15 : player2.x - 5;
      display.fillRect(kickX, player2.y + 10, 8, 3, SSD1306_WHITE);
    }
  }
  
  display.display();
}

void drawCharacter(Character c, int playerNum) {
  // Draw body
  display.fillRect(c.x, c.y, 10, 15, SSD1306_WHITE); // Body
  
  // Draw head
  display.fillCircle(c.x + 5, c.y - 3, 4, SSD1306_WHITE);
  
  // Draw arms based on action
  if(c.isAttacking && c.action == 1) { // Punching
    if(c.facingRight) {
      display.drawLine(c.x + 10, c.y + 3, c.x + 15, c.y, SSD1306_WHITE); // Right arm punching forward
    } else {
      display.drawLine(c.x, c.y + 3, c.x - 5, c.y, SSD1306_WHITE); // Left arm punching forward
    }
  } else {
    // Normal arms
    display.drawLine(c.x - 2, c.y + 3, c.x + 2, c.y, SSD1306_WHITE); // Left arm
    display.drawLine(c.x + 8, c.y + 3, c.x + 12, c.y, SSD1306_WHITE); // Right arm
  }
  
  // Draw legs
  display.drawLine(c.x + 2, c.y + 15, c.x, c.y + 20, SSD1306_WHITE); // Left leg
  display.drawLine(c.x + 8, c.y + 15, c.x + 10, c.y + 20, SSD1306_WHITE); // Right leg
  
  // Draw player number indicator
  display.setCursor(c.x, c.y - 12);
  display.print("P");
  display.print(playerNum);
}

void drawHealthBar() {
  // Player 1 health bar (top left)
  display.drawRect(0, 0, 50, 8, SSD1306_WHITE);
  int p1HealthWidth = (player1.health * 48) / MAX_HEALTH;
  display.fillRect(1, 1, p1HealthWidth, 6, SSD1306_WHITE);
  display.setCursor(2, 1);
  display.print("P1");
  
  // Player 2 health bar (top right)
  display.drawRect(78, 0, 50, 8, SSD1306_WHITE);
  int p2HealthWidth = (player2.health * 48) / MAX_HEALTH;
  display.fillRect(79, 1, p2HealthWidth, 6, SSD1306_WHITE);
  display.setCursor(90, 1);
  display.print("P2");
}

void drawStartScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 10);
  display.print("MORTAL COMBAT 1");
  
  display.setTextSize(1);
  display.setCursor(10, 25);
  display.print("Player 1: Pins 2-5");
  
  display.setCursor(10, 35);
  display.print("Player 2: Pins 6,7,9,10");
  
  display.setCursor(25, 50);
  display.print("Press PUNCH to start");
  
  display.display();
}

void drawGameOverScreen() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 20);
  
  if(winner == 1) {
    display.print("P1 WINS!");
    playWinSound();
  } else if(winner == 2) {
    display.print("P2 WINS!");
    playWinSound();
  }
  
  display.setTextSize(1);
  display.setCursor(15, 45);
  display.print("Press RESET to restart");
  
  display.display();
}

void playSound(int frequency, int duration) {
  tone(BUZZER_PIN, frequency, duration);
  delay(duration);
  noTone(BUZZER_PIN);
}

void playWinSound() {
  playSound(523, 150); // C5
  delay(50);
  playSound(659, 150); // E5
  delay(50);
  playSound(784, 150); // G5
  delay(50);
  playSound(1047, 300); // C6
}