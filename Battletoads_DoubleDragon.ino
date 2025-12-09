// Battletoads & Double Dragon - Arduino Uno Beat 'em Up Game
// 
// Game Features:
// - Graphics: Sprite-based for characters, attacks, and background objects
// - Controls: 6 buttons (up, down, left, right, punch, kick)
// - Sound: Buzzer for sound effects and background music
// - Display: 0.96-inch IIC serial 4-pin white OLED SSD1306
// - Character selection and simple enemy AI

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
const int PIN_UP = 2;
const int PIN_DOWN = 3;
const int PIN_LEFT = 4;
const int PIN_RIGHT = 5;
const int PIN_PUNCH = 6;
const int PIN_KICK = 7;
const int BUZZER_PIN = 8;

// Game constants
const int PLAYER_WIDTH = 16;
const int PLAYER_HEIGHT = 24;
const int ENEMY_WIDTH = 16;
const int ENEMY_HEIGHT = 24;
const int MAX_ENEMIES = 5;

// Game state
enum GameState {
  MENU,
  CHARACTER_SELECT,
  GAME_PLAY,
  GAME_OVER
};

// Player structure
struct Player {
  int x, y;
  int health;
  int facing; // 1 for right, -1 for left
  bool isCrouching;
  bool isJumping;
  bool isAttacking;
  int attackType; // 0 = none, 1 = punch, 2 = kick
};

// Enemy structure
struct Enemy {
  int x, y;
  int health;
  int facing;
  bool active;
  int state; // 0 = idle, 1 = walking, 2 = attacking
};

// Game variables
GameState currentState = CHARACTER_SELECT;
Player player;
Enemy enemies[MAX_ENEMIES];
int selectedCharacter = 0;
int score = 0;
int level = 1;

void setup() {
  Serial.begin(9600);
  
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.display();
  
  // Initialize pins
  pinMode(PIN_UP, INPUT_PULLUP);
  pinMode(PIN_DOWN, INPUT_PULLUP);
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_RIGHT, INPUT_PULLUP);
  pinMode(PIN_PUNCH, INPUT_PULLUP);
  pinMode(PIN_KICK, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Initialize game
  initializeGame();
}

void initializeGame() {
  // Set initial player position
  player.x = 30;
  player.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 10;
  player.health = 100;
  player.facing = 1;
  player.isCrouching = false;
  player.isJumping = false;
  player.isAttacking = false;
  player.attackType = 0;
  
  // Initialize enemies
  for(int i = 0; i < MAX_ENEMIES; i++) {
    enemies[i].active = false;
  }
  
  // Add first enemy
  spawnEnemy(100, SCREEN_HEIGHT - ENEMY_HEIGHT - 10);
}

void spawnEnemy(int x, int y) {
  for(int i = 0; i < MAX_ENEMIES; i++) {
    if(!enemies[i].active) {
      enemies[i].x = x;
      enemies[i].y = y;
      enemies[i].health = 50;
      enemies[i].facing = -1; // facing left toward player
      enemies[i].active = true;
      enemies[i].state = 1; // walking
      break;
    }
  }
}

void loop() {
  handleInput();
  
  if(currentState == GAME_PLAY) {
    updateGame();
  }
  
  render();
  
  delay(50); // ~20 FPS
}

void handleInput() {
  if(currentState == CHARACTER_SELECT) {
    if(!digitalRead(PIN_LEFT) || !digitalRead(PIN_RIGHT)) {
      // Toggle character selection
      selectedCharacter = 1 - selectedCharacter;
      playSound(1);
      delay(200);
    }
    if(!digitalRead(PIN_PUNCH)) {
      currentState = GAME_PLAY;
      playSound(2);
    }
  }
  else if(currentState == GAME_PLAY) {
    // Movement
    player.isCrouching = false;
    
    if(!digitalRead(PIN_UP) && !player.isJumping) {
      player.isJumping = true;
      playSound(3);
    }
    
    if(!digitalRead(PIN_DOWN)) {
      player.isCrouching = true;
    }
    
    if(!digitalRead(PIN_LEFT)) {
      player.x -= 2;
      player.facing = -1;
      if(player.x < 0) player.x = 0;
    }
    
    if(!digitalRead(PIN_RIGHT)) {
      player.x += 2;
      player.facing = 1;
      if(player.x > SCREEN_WIDTH - PLAYER_WIDTH) player.x = SCREEN_WIDTH - PLAYER_WIDTH;
    }
    
    // Attacks
    if(!digitalRead(PIN_PUNCH) && !player.isAttacking) {
      player.isAttacking = true;
      player.attackType = 1; // punch
      playSound(4);
      delay(100); // prevent multiple inputs
    }
    
    if(!digitalRead(PIN_KICK) && !player.isAttacking) {
      player.isAttacking = true;
      player.attackType = 2; // kick
      playSound(5);
      delay(100); // prevent multiple inputs
    }
  }
}

void updateGame() {
  // Update player state
  if(player.isJumping) {
    static int jumpCounter = 0;
    if(jumpCounter < 10) {
      player.y -= 3; // Jump up
    } else if(jumpCounter < 20) {
      player.y += 3; // Fall down
    } else {
      player.isJumping = false;
      jumpCounter = 0;
      // Ensure player is on ground
      player.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 10;
    }
    jumpCounter++;
  }
  
  // Update player attack state
  if(player.isAttacking) {
    static int attackCounter = 0;
    attackCounter++;
    if(attackCounter > 10) {
      player.isAttacking = false;
      player.attackType = 0;
      attackCounter = 0;
    }
  }
  
  // Update enemies
  for(int i = 0; i < MAX_ENEMIES; i++) {
    if(enemies[i].active) {
      // Simple AI: move toward player
      if(enemies[i].x > player.x + 30) {
        enemies[i].x -= 1;
        enemies[i].facing = -1;
      } else if(enemies[i].x < player.x - 30) {
        enemies[i].x += 1;
        enemies[i].facing = 1;
      }
      
      // Check for attack on player
      if(abs(enemies[i].x - player.x) < 20 && abs(enemies[i].y - player.y) < 20) {
        if(random(100) < 5) { // 5% chance to attack
          player.health -= 5;
          playSound(6);
        }
      }
    }
  }
  
  // Check for player attacks hitting enemies
  checkPlayerAttackCollisions();
  
  // Check win/lose conditions
  if(player.health <= 0) {
    currentState = GAME_OVER;
  }
  
  // Spawn more enemies if needed
  int activeEnemies = 0;
  for(int i = 0; i < MAX_ENEMIES; i++) {
    if(enemies[i].active) activeEnemies++;
  }
  
  if(activeEnemies < 2 && random(100) < 2) {
    spawnEnemy(SCREEN_WIDTH - 20, SCREEN_HEIGHT - ENEMY_HEIGHT - 10);
  }
}

void checkPlayerAttackCollisions() {
  for(int i = 0; i < MAX_ENEMIES; i++) {
    if(enemies[i].active) {
      // Check if player attack hits enemy
      if(player.isAttacking) {
        int attackX = player.facing > 0 ? player.x + PLAYER_WIDTH : player.x - 10;
        int attackY = player.y;
        
        if(abs(attackX - enemies[i].x) < 20 && abs(attackY - enemies[i].y) < 20) {
          enemies[i].health -= player.attackType == 1 ? 15 : 20; // Punch: 15, Kick: 20
          score += player.attackType == 1 ? 10 : 15; // More points for kicks
          
          if(enemies[i].health <= 0) {
            enemies[i].active = false;
            score += 50; // Bonus for defeating enemy
            playSound(7);
          } else {
            playSound(8); // Hit sound
          }
        }
      }
    }
  }
}

void render() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  switch(currentState) {
    case CHARACTER_SELECT:
      drawCharacterSelect();
      break;
    case GAME_PLAY:
      drawGamePlay();
      break;
    case GAME_OVER:
      drawGameOver();
      break;
  }
  
  display.display();
}

void drawCharacterSelect() {
  display.setCursor(20, 10);
  display.println("SELECT CHARACTER");
  
  // Draw character options
  if(selectedCharacter == 0) {
    display.fillRect(10, 30, 40, 40, SSD1306_INVERSE);
    display.setCursor(15, 35);
    display.println("RASH");
  } else {
    display.drawRect(10, 30, 40, 40, SSD1306_WHITE);
    display.setCursor(15, 35);
    display.println("RASH");
  }
  
  if(selectedCharacter == 1) {
    display.fillRect(70, 30, 40, 40, SSD1306_INVERSE);
    display.setCursor(75, 35);
    display.println("SLASH");
  } else {
    display.drawRect(70, 30, 40, 40, SSD1306_WHITE);
    display.setCursor(75, 35);
    display.println("SLASH");
  }
  
  display.setCursor(10, 50);
  display.println("Press PUNCH to start");
}

void drawGamePlay() {
  // Draw player
  drawPlayer();
  
  // Draw enemies
  for(int i = 0; i < MAX_ENEMIES; i++) {
    if(enemies[i].active) {
      drawEnemyWithHealth(enemies[i].x, enemies[i].y, enemies[i].facing, enemies[i].health);
    }
  }
  
  // Draw UI
  display.fillRect(0, 0, SCREEN_WIDTH, 8, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(2, 1);
  display.print("HP:");
  display.print(player.health);
  display.print(" S:");
  display.print(score);
  display.print(" L:");
  display.print(level);
  display.setTextColor(SSD1306_WHITE);
  
  // Draw ground
  display.drawLine(0, SCREEN_HEIGHT - 10, SCREEN_WIDTH, SCREEN_HEIGHT - 10, SSD1306_WHITE);
}

void drawPlayer() {
  // Body
  display.fillRect(player.x, player.y, PLAYER_WIDTH, PLAYER_HEIGHT, SSD1306_WHITE);
  
  // Draw attack if active
  if(player.isAttacking) {
    int attackX = player.facing > 0 ? player.x + PLAYER_WIDTH : player.x - 10;
    if(player.attackType == 1) { // Punch
      display.fillRect(attackX, player.y + 5, 10, 5, SSD1306_WHITE);
    } else { // Kick
      display.fillRect(attackX, player.y + PLAYER_HEIGHT - 5, 10, 5, SSD1306_WHITE);
    }
  }
  
  // Draw crouch indicator
  if(player.isCrouching) {
    display.fillRect(player.x + 2, player.y + PLAYER_HEIGHT, PLAYER_WIDTH - 4, 3, SSD1306_WHITE);
  }
}

void drawEnemyWithHealth(int x, int y, int facing, int health) {
  // Body
  display.fillRect(x, y, ENEMY_WIDTH, ENEMY_HEIGHT, SSD1306_WHITE);
  
  // Health bar
  display.drawRect(x, y - 5, ENEMY_WIDTH, 3, SSD1306_WHITE);
  int healthWidth = (ENEMY_WIDTH * health) / 50;  // 50 is max enemy health
  display.fillRect(x, y - 5, healthWidth, 3, SSD1306_WHITE);
}

void drawGameOver() {
  display.setCursor(30, 25);
  display.println("GAME OVER");
  display.setCursor(20, 35);
  display.print("Score: ");
  display.println(score);
  display.setCursor(10, 45);
  display.println("Press RESET to restart");
}

// Sound functions
void playSound(int soundType) {
  switch(soundType) {
    case 1: // Selection sound
      tone(BUZZER_PIN, 523, 100); // C5
      break;
    case 2: // Start game sound
      tone(BUZZER_PIN, 784, 200); // G5
      delay(100);
      tone(BUZZER_PIN, 1047, 300); // C6
      break;
    case 3: // Jump sound
      tone(BUZZER_PIN, 659, 150); // E5
      break;
    case 4: // Punch sound
      tone(BUZZER_PIN, 330, 50); // E4
      break;
    case 5: // Kick sound
      tone(BUZZER_PIN, 294, 100); // D4
      break;
    case 6: // Hit by enemy
      tone(BUZZER_PIN, 220, 200); // A3
      break;
    case 7: // Enemy defeated
      tone(BUZZER_PIN, 1047, 100); // C6
      delay(50);
      tone(BUZZER_PIN, 1319, 100); // E6
      delay(50);
      tone(BUZZER_PIN, 1568, 200); // G6
      break;
    case 8: // Hit enemy
      tone(BUZZER_PIN, 440, 50); // A4
      break;
  }
}