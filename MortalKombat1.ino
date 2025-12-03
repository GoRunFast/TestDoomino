/*
 * Mortal Kombat 1 for Arduino Uno
 * 
 * Features:
 * - 4 characters: Subzero, Scorpion, Liu Kang, Raiden
 * - 6 button controls: UP, DOWN, BACK, FORWARD, PUNCH, KICK
 * - OLED display (0.96 inch I2C SSD1306)
 * - Buzzer for sound effects
 * - 2 modes: Player vs Player and Player vs Computer
 */

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin definitions
#define BUTTON_UP 2
#define BUTTON_DOWN 3
#define BUTTON_BACK 4
#define BUTTON_FORWARD 5
#define BUTTON_PUNCH 6
#define BUTTON_KICK 7
#define BUZZER_PIN 8

// Game states
#define STATE_MENU 0
#define STATE_CHARACTER_SELECT 1
#define STATE_GAME 2
#define STATE_GAME_OVER 3

// Character states
#define CHAR_IDLE 0
#define CHAR_WALKING 1
#define CHAR_JUMPING 2
#define CHAR_CROUCHING 3
#define CHAR_PUNCHING 4
#define CHAR_KICKING 5
#define CHAR_BLOCKING 6
#define CHAR_HIT 7
#define CHAR_WALKING_BACK 8

// Game modes
#define MODE_PVP 0
#define MODE_PVC 1

// Character definitions
#define CHAR_SUBZERO 0
#define CHAR_SCORPION 1
#define CHAR_LIUKANG 2
#define CHAR_RAIDEN 3

// Character struct
struct Character {
  int x;
  int y;
  int health;
  int maxHealth;
  int state;
  int direction; // 1 for right, -1 for left
  int selectedChar;
  bool isBlocking;
  int attackCooldown;
  int hitCooldown;
  int animationFrame;
};

// Game variables
int gameState = STATE_MENU;
int gameMode = MODE_PVP;
int menuSelection = 0;
int charSelectPlayer1 = 0;
int charSelectPlayer2 = 0;
unsigned long lastFrameTime = 0;
const int frameRate = 30; // ~33ms per frame
int player1Wins = 0;
int player2Wins = 0;

// Characters
Character player1 = {20, 40, 100, 100, CHAR_IDLE, 1, CHAR_SUBZERO, false, 0, 0, 0};
Character player2 = {100, 40, 100, 100, CHAR_IDLE, -1, CHAR_SCORPION, false, 0, 0, 0};

// Button states
bool buttonStates[6] = {false, false, false, false, false, false};
bool lastButtonStates[6] = {false, false, false, false, false, false};

// Character sprites (simplified for Arduino memory constraints)
// These are basic shapes for demonstration - in a real implementation, 
// you would use actual sprite data
const uint8_t subzeroSprite[] PROGMEM = {
  // Basic character shape
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const uint8_t scorpionSprite[] PROGMEM = {
  // Basic character shape
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const uint8_t liukangSprite[] PROGMEM = {
  // Basic character shape
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const uint8_t raidenSprite[] PROGMEM = {
  // Basic character shape
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

void setup() {
  Serial.begin(9600);
  
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.display();
  
  // Initialize buttons as inputs with pull-up resistors
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_BACK, INPUT_PULLUP);
  pinMode(BUTTON_FORWARD, INPUT_PULLUP);
  pinMode(BUTTON_PUNCH, INPUT_PULLUP);
  pinMode(BUTTON_KICK, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Initialize buzzer
  digitalWrite(BUZZER_PIN, LOW);
  
  Serial.println("Mortal Kombat 1 for Arduino Uno initialized");
}

void loop() {
  unsigned long currentTime = millis();
  
  // Control frame rate
  if (currentTime - lastFrameTime >= (1000 / frameRate)) {
    lastFrameTime = currentTime;
    
    readButtons();
    updateGame();
    render();
  }
}

void readButtons() {
  // Store previous states
  for(int i = 0; i < 6; i++) {
    lastButtonStates[i] = buttonStates[i];
  }
  
  // Read current button states
  buttonStates[0] = !digitalRead(BUTTON_UP);
  buttonStates[1] = !digitalRead(BUTTON_DOWN);
  buttonStates[2] = !digitalRead(BUTTON_BACK);
  buttonStates[3] = !digitalRead(BUTTON_FORWARD);
  buttonStates[4] = !digitalRead(BUTTON_PUNCH);
  buttonStates[5] = !digitalRead(BUTTON_KICK);
}

void updateGame() {
  switch(gameState) {
    case STATE_MENU:
      updateMenu();
      break;
    case STATE_CHARACTER_SELECT:
      updateCharacterSelect();
      break;
    case STATE_GAME:
      updateGameplay();
      break;
    case STATE_GAME_OVER:
      updateGameOver();
      break;
  }
}

void updateMenu() {
  if(buttonStates[3] && !lastButtonStates[3]) { // Forward button pressed
    menuSelection = (menuSelection + 1) % 2; // Cycle between modes
  }
  if(buttonStates[2] && !lastButtonStates[2]) { // Back button pressed
    menuSelection = (menuSelection + 1) % 2; // Cycle between modes
  }
  if(buttonStates[4] && !lastButtonStates[4]) { // Punch button pressed
    gameMode = menuSelection;
    gameState = STATE_CHARACTER_SELECT;
  }
}

void updateCharacterSelect() {
  // Player 1 selection (using up/down buttons)
  if(buttonStates[0] && !lastButtonStates[0]) { // Up button pressed
    charSelectPlayer1 = (charSelectPlayer1 + 1) % 4;
  }
  if(buttonStates[1] && !lastButtonStates[1]) { // Down button pressed
    charSelectPlayer1 = (charSelectPlayer1 + 3) % 4; // Subtract 1 with wrap
  }
  
  // Player 2 selection (using forward/back buttons in PVP mode)
  if(gameMode == MODE_PVP) {
    if(buttonStates[3] && !lastButtonStates[3]) { // Forward button pressed
      charSelectPlayer2 = (charSelectPlayer2 + 1) % 4;
    }
    if(buttonStates[2] && !lastButtonStates[2]) { // Back button pressed
      charSelectPlayer2 = (charSelectPlayer2 + 3) % 4; // Subtract 1 with wrap
    }
  } else {
    // In PVC mode, player 2 is randomly selected
    if(buttonStates[4] && !lastButtonStates[4]) { // Punch button pressed
      charSelectPlayer2 = random(4); // Random character for computer
    }
  }
  
  // Confirm selection (punch or kick)
  if((buttonStates[4] && !lastButtonStates[4]) || (buttonStates[5] && !lastButtonStates[5])) {
    // Set up characters based on selection
    player1.selectedChar = charSelectPlayer1;
    player2.selectedChar = charSelectPlayer2;
    
    // Reset character positions and stats
    resetCharacters();
    
    gameState = STATE_GAME;
  }
}

void updateGameplay() {
  // Update cooldowns
  if(player1.attackCooldown > 0) player1.attackCooldown--;
  if(player2.attackCooldown > 0) player2.attackCooldown--;
  if(player1.hitCooldown > 0) player1.hitCooldown--;
  if(player2.hitCooldown > 0) player2.hitCooldown--;
  
  // Update player 1 based on button inputs
  if(buttonStates[0] && !player1.isBlocking) { // Up
    if(player1.state != CHAR_JUMPING) {
      player1.state = CHAR_JUMPING;
      // In a real implementation, we would have a jump physics system
    }
  } else if(buttonStates[1] && !player1.isBlocking) { // Down
    player1.state = CHAR_CROUCHING;
    player1.y = 45; // Lower position when crouching
  } else if(!buttonStates[0] && player1.state == CHAR_JUMPING) {
    player1.state = CHAR_IDLE;
    player1.y = 40; // Return to normal position
  } else if(!buttonStates[1] && player1.state == CHAR_CROUCHING) {
    player1.state = CHAR_IDLE;
    player1.y = 40; // Return to normal position
  }
  
  if(buttonStates[2] && !buttonStates[3] && !player1.isBlocking) { // Back (not forward)
    player1.x = max(0, player1.x - 2);
    player1.state = CHAR_WALKING_BACK;
    player1.direction = -1;
  } else if(buttonStates[3] && !buttonStates[2] && !player1.isBlocking) { // Forward (not back)
    player1.x = min(60, player1.x + 2); // Limit to avoid overlapping with player2
    player1.state = CHAR_WALKING;
    player1.direction = 1;
  } else if(player1.state == CHAR_WALKING || player1.state == CHAR_WALKING_BACK) {
    player1.state = CHAR_IDLE;
  }
  
  if(buttonStates[4] && player1.attackCooldown == 0) { // Punch
    player1.state = CHAR_PUNCHING;
    player1.attackCooldown = 20; // Cooldown before next attack
    
    // Check if punch hits opponent
    if(abs(player1.x - player2.x) < 20 && abs(player1.y - player2.y) < 10 && player2.state != CHAR_BLOCKING) {
      player2.health -= 10;
      player2.state = CHAR_HIT;
      player2.hitCooldown = 15;
      playHitSound();
    }
  }
  
  if(buttonStates[5] && player1.attackCooldown == 0) { // Kick
    player1.state = CHAR_KICKING;
    player1.attackCooldown = 25; // Cooldown before next attack
    
    // Check if kick hits opponent
    if(abs(player1.x - player2.x) < 20 && abs(player1.y - player2.y) < 10 && player2.state != CHAR_BLOCKING) {
      player2.health -= 15;
      player2.state = CHAR_HIT;
      player2.hitCooldown = 15;
      playHitSound();
    }
  }
  
  // Block with back button
  if(buttonStates[2] && (buttonStates[4] || buttonStates[5])) { // Back + attack = block
    player1.isBlocking = true;
  } else {
    player1.isBlocking = false;
  }
  
  // Player 2 controls (for PVP) or AI (for PVC)
  if(gameMode == MODE_PVP) {
    // Player 2 controls with additional buttons (in a real implementation, you'd have more buttons)
    // For now, simulate with different button combinations
    
    // Simulate player 2 controls for demo purposes
    if(buttonStates[0] && !player2.isBlocking) { // Up (using same button as player 1)
      if(player2.state != CHAR_JUMPING) {
        player2.state = CHAR_JUMPING;
      }
    } else if(buttonStates[1] && !player2.isBlocking) { // Down
      player2.state = CHAR_CROUCHING;
      player2.y = 45;
    } else if(!buttonStates[0] && player2.state == CHAR_JUMPING) {
      player2.state = CHAR_IDLE;
      player2.y = 40;
    } else if(!buttonStates[1] && player2.state == CHAR_CROUCHING) {
      player2.state = CHAR_IDLE;
      player2.y = 40;
    }
    
    if(buttonStates[2] && !buttonStates[3] && !player2.isBlocking) { // Back
      player2.x = max(60, player2.x - 2); // Keep on right side
      player2.state = CHAR_WALKING_BACK;
      player2.direction = -1;
    } else if(buttonStates[3] && !buttonStates[2] && !player2.isBlocking) { // Forward
      player2.x = min(108, player2.x + 2); // Keep on right side
      player2.state = CHAR_WALKING;
      player2.direction = 1;
    } else if(player2.state == CHAR_WALKING || player2.state == CHAR_WALKING_BACK) {
      player2.state = CHAR_IDLE;
    }
    
    if(buttonStates[4] && player2.attackCooldown == 0) { // Punch
      player2.state = CHAR_PUNCHING;
      player2.attackCooldown = 20;
      
      // Check if punch hits opponent
      if(abs(player2.x - player1.x) < 20 && abs(player2.y - player1.y) < 10 && player1.state != CHAR_BLOCKING) {
        player1.health -= 10;
        player1.state = CHAR_HIT;
        player1.hitCooldown = 15;
        playHitSound();
      }
    }
    
    if(buttonStates[5] && player2.attackCooldown == 0) { // Kick
      player2.state = CHAR_KICKING;
      player2.attackCooldown = 25;
      
      // Check if kick hits opponent
      if(abs(player2.x - player1.x) < 20 && abs(player2.y - player1.y) < 10 && player1.state != CHAR_BLOCKING) {
        player1.health -= 15;
        player1.state = CHAR_HIT;
        player1.hitCooldown = 15;
        playHitSound();
      }
    }
    
    // Block with back button
    if(buttonStates[2] && (buttonStates[4] || buttonStates[5])) { // Back + attack = block
      player2.isBlocking = true;
    } else {
      player2.isBlocking = false;
    }
  } else {
    // Computer AI
    updateComputerAI();
  }
  
  // Check for game over
  if(player1.health <= 0) {
    player2Wins++;
    gameState = STATE_GAME_OVER;
  } else if(player2.health <= 0) {
    player1Wins++;
    gameState = STATE_GAME_OVER;
  }
}

void updateComputerAI() {
  // Simple AI behavior
  static unsigned long lastAIUpdate = 0;
  if(millis() - lastAIUpdate < 500) return; // Update every 500ms
  lastAIUpdate = millis();
  
  // Simple movement logic
  int distance = abs(player2.x - player1.x);
  
  if(distance > 30) {
    // Move closer to player 1
    if(player2.x < player1.x) {
      player2.x = min(108, player2.x + 1);
      player2.state = CHAR_WALKING;
      player2.direction = 1;
    } else {
      player2.x = max(60, player2.x - 1);
      player2.state = CHAR_WALKING_BACK;
      player2.direction = -1;
    }
  } else if(distance < 20) {
    // Move away from player 1
    if(player2.x < player1.x) {
      player2.x = max(60, player2.x - 1);
      player2.state = CHAR_WALKING_BACK;
      player2.direction = -1;
    } else {
      player2.x = min(108, player2.x + 1);
      player2.state = CHAR_WALKING;
      player2.direction = 1;
    }
  }
  
  // Simple attack logic
  if(random(100) < 30 && player2.attackCooldown == 0) { // 30% chance to attack
    if(random(2) == 0) {
      // Punch
      player2.state = CHAR_PUNCHING;
      player2.attackCooldown = 20;
      
      // Check if punch hits opponent
      if(abs(player2.x - player1.x) < 20 && abs(player2.y - player1.y) < 10 && player1.state != CHAR_BLOCKING) {
        player1.health -= 10;
        player1.state = CHAR_HIT;
        player1.hitCooldown = 15;
        playHitSound();
      }
    } else {
      // Kick
      player2.state = CHAR_KICKING;
      player2.attackCooldown = 25;
      
      // Check if kick hits opponent
      if(abs(player2.x - player1.x) < 20 && abs(player2.y - player1.y) < 10 && player1.state != CHAR_BLOCKING) {
        player1.health -= 15;
        player1.state = CHAR_HIT;
        player1.hitCooldown = 15;
        playHitSound();
      }
    }
  }
  
  // Simple blocking logic
  if(random(100) < 20) { // 20% chance to block
    player2.isBlocking = true;
  } else {
    player2.isBlocking = false;
  }
}

void updateGameOver() {
  // Return to character select after a delay or button press
  static unsigned long gameOverStartTime = 0;
  if(gameOverStartTime == 0) {
    gameOverStartTime = millis();
    playGameOverSound();
  }
  
  if(buttonStates[4] || buttonStates[5] || (millis() - gameOverStartTime > 3000)) {
    resetCharacters();
    gameState = STATE_CHARACTER_SELECT;
    gameOverStartTime = 0;
  }
}

void resetCharacters() {
  player1.x = 20;
  player1.y = 40;
  player1.health = player1.maxHealth;
  player1.state = CHAR_IDLE;
  player1.direction = 1;
  player1.isBlocking = false;
  player1.attackCooldown = 0;
  player1.hitCooldown = 0;
  
  player2.x = 100;
  player2.y = 40;
  player2.health = player2.maxHealth;
  player2.state = CHAR_IDLE;
  player2.direction = -1;
  player2.isBlocking = false;
  player2.attackCooldown = 0;
  player2.hitCooldown = 0;
}

void render() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  switch(gameState) {
    case STATE_MENU:
      renderMenu();
      break;
    case STATE_CHARACTER_SELECT:
      renderCharacterSelect();
      break;
    case STATE_GAME:
      renderGameplay();
      break;
    case STATE_GAME_OVER:
      renderGameOver();
      break;
  }
  
  display.display();
}

void renderMenu() {
  display.setCursor(30, 10);
  display.println("MORTAL KOMBAT 1");
  
  display.setCursor(20, 25);
  display.println("Player vs Player");
  
  display.setCursor(20, 35);
  display.println("Player vs CPU");
  
  // Highlight selected option
  display.fillRect(10, 24 + (menuSelection * 10), 5, 5, SSD1306_WHITE);
  
  display.setCursor(10, 50);
  display.println("Punch: Select");
}

void renderCharacterSelect() {
  display.setCursor(10, 0);
  display.println("SELECT YOUR FIGHTER");
  
  // Player 1 selection
  display.setCursor(10, 15);
  display.print("P1: ");
  printCharacterName(charSelectPlayer1);
  
  // Player 2 selection
  display.setCursor(10, 25);
  display.print("P2: ");
  printCharacterName(charSelectPlayer2);
  
  if(gameMode == MODE_PVC) {
    display.setCursor(10, 35);
    display.println("Computer will select");
  }
  
  display.setCursor(10, 50);
  display.println("Punch/Kick: Confirm");
}

void renderGameplay() {
  // Draw health bars
  drawHealthBar(0, 0, player1.health, player1.maxHealth, "P1");
  drawHealthBar(0, 10, player2.health, player2.maxHealth, "P2");
  
  // Draw characters
  drawCharacter(&player1);
  drawCharacter(&player2);
  
  // Draw wins
  display.setCursor(0, 55);
  display.print("P1 Wins: ");
  display.print(player1Wins);
  
  display.setCursor(70, 55);
  display.print("P2 Wins: ");
  display.print(player2Wins);
}

void renderGameOver() {
  display.setCursor(30, 20);
  if(player1.health <= 0) {
    display.println("PLAYER 2 WINS!");
  } else {
    display.println("PLAYER 1 WINS!");
  }
  
  display.setCursor(20, 40);
  display.println("Press any button");
  display.setCursor(20, 50);
  display.println("to continue");
}

void printCharacterName(int charId) {
  switch(charId) {
    case CHAR_SUBZERO:
      display.println("SUBZERO");
      break;
    case CHAR_SCORPION:
      display.println("SCORPION");
      break;
    case CHAR_LIUKANG:
      display.println("LIU KANG");
      break;
    case CHAR_RAIDEN:
      display.println("RAIDEN");
      break;
  }
}

void drawHealthBar(int x, int y, int health, int maxHealth, const char* label) {
  // Draw label
  display.setCursor(x, y);
  display.print(label);
  
  // Draw health bar background
  display.drawRect(x, y + 8, 50, 6, SSD1306_WHITE);
  
  // Draw health
  int healthWidth = (health * 48) / maxHealth; // 48 = 50 - 2 (for border)
  if(healthWidth > 0) {
    display.fillRect(x + 1, y + 9, healthWidth, 4, SSD1306_WHITE);
  }
  
  // Draw health text
  display.setCursor(x + 55, y + 8);
  display.print(health);
}

void drawCharacter(Character* character) {
  // In a real implementation, we would draw actual sprites
  // For this simplified version, we'll draw a basic rectangle
  
  int spriteWidth = 16;
  int spriteHeight = 16;
  
  // Draw character based on selected character
  switch(character->selectedChar) {
    case CHAR_SUBZERO:
      display.fillRect(character->x, character->y, spriteWidth, spriteHeight, SSD1306_WHITE);
      break;
    case CHAR_SCORPION:
      display.fillRect(character->x, character->y, spriteWidth, spriteHeight, SSD1306_WHITE);
      break;
    case CHAR_LIUKANG:
      display.fillRect(character->x, character->y, spriteWidth, spriteHeight, SSD1306_WHITE);
      break;
    case CHAR_RAIDEN:
      display.fillRect(character->x, character->y, spriteWidth, spriteHeight, SSD1306_WHITE);
      break;
  }
  
  // Draw blocking indicator
  if(character->isBlocking) {
    display.drawLine(character->x - 2, character->y + 2, character->x - 2, character->y + 14, SSD1306_WHITE);
  }
  
  // Draw attack indicator
  if(character->state == CHAR_PUNCHING) {
    display.drawLine(character->x + spriteWidth, character->y + 8, character->x + spriteWidth + 8, character->y + 8, SSD1306_WHITE);
  } else if(character->state == CHAR_KICKING) {
    display.drawLine(character->x + spriteWidth, character->y + 12, character->x + spriteWidth + 8, character->y + 12, SSD1306_WHITE);
  }
}

// Sound functions
void playHitSound() {
  // Play a simple hit sound using the buzzer
  tone(BUZZER_PIN, 1000, 100);
}

void playGameOverSound() {
  // Play a simple game over sound
  tone(BUZZER_PIN, 500, 500);
  delay(550);
  tone(BUZZER_PIN, 300, 500);
}