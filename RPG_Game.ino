/*
 * Arduino Third-Person RPG Game
 * Features:
 * - Sprite-based graphics on SSD1306 OLED display
 * - 6-button controls: up, down, left, right, attack, use
 * - Sound effects on buzzer
 * - Simple NPC AI
 * - RPG mechanics (health, inventory, etc.)
 */

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <avr/pgmspace.h>

// Display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pin definitions
#define BUZZER_PIN 8
#define BUTTON_UP 2
#define BUTTON_DOWN 3
#define BUTTON_LEFT 4
#define BUTTON_RIGHT 5
#define BUTTON_ATTACK 6
#define BUTTON_USE 7

// Game constants
#define PLAYER_SPEED 1
#define MAX_NPCS 5
#define MAX_ITEMS 10
#define MAP_WIDTH 50
#define MAP_HEIGHT 50

// Player structure
struct Player {
  int x, y;
  int health;
  int maxHealth;
  int level;
  int exp;
  int inventory[MAX_ITEMS];
  int inventoryCount;
  int facing; // 0=up, 1=right, 2=down, 3=left
};

// NPC structure
struct NPC {
  int x, y;
  int health;
  int type; // 0=friendly, 1=enemy
  int active;
  int moveTimer;
};

// Item structure
struct Item {
  int x, y;
  int type; // 0=health potion, 1=weapon, 2=armor
  int active;
};

// Game state
Player player;
NPC npcs[MAX_NPCS];
Item items[MAX_ITEMS];
char gameMap[MAP_WIDTH][MAP_HEIGHT];
int cameraX, cameraY;
int gameState; // 0=title, 1=playing, 2=gameOver, 3=pause
int lastButtonState[6];
int currentButtonState[6];
int gameTimer;

// Sound frequencies
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523

// Sprite data - simplified for memory constraints
// Player sprite (4x4 pixels)
const unsigned char playerSprite[] PROGMEM = {
  0x00, 0x18, 0x18, 0x00,  // 00011000
  0x00, 0x6C, 0x6C, 0x00,  // 01101100
  0x00, 0xFE, 0xFE, 0x00,  // 11111110
  0x00, 0x7E, 0x7E, 0x00   // 01111110
};

// NPC sprite (4x4 pixels)
const unsigned char npcSprite[] PROGMEM = {
  0x00, 0x18, 0x18, 0x00,  // 00011000
  0x00, 0x6C, 0x44, 0x00,  // 01100100
  0x00, 0xFE, 0x7E, 0x00,  // 11110111
  0x00, 0x7E, 0x3C, 0x00   // 01111100
};

// Enemy sprite (4x4 pixels)
const unsigned char enemySprite[] PROGMEM = {
  0x00, 0x18, 0x18, 0x00,  // 00011000
  0x00, 0x7E, 0x7E, 0x00,  // 01111110
  0x00, 0xFE, 0xFE, 0x00,  // 11111110
  0x00, 0x3C, 0x3C, 0x00   // 00111100
};

// Item sprite (2x2 pixels)
const unsigned char itemSprite[] PROGMEM = {
  0x00, 0x0F,  // 00001111
  0x00, 0x0F   // 00001111
};

void setup() {
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    // If display doesn't initialize, halt
    while(true);
  }
  
  display.clearDisplay();
  display.display();
  
  // Initialize pins
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  pinMode(BUTTON_ATTACK, INPUT_PULLUP);
  pinMode(BUTTON_USE, INPUT_PULLUP);
  
  // Initialize game
  initGame();
}

void initGame() {
  // Initialize player
  player.x = MAP_WIDTH / 2;
  player.y = MAP_HEIGHT / 2;
  player.health = 100;
  player.maxHealth = 100;
  player.level = 1;
  player.exp = 0;
  player.inventoryCount = 0;
  player.facing = 0;
  
  // Clear inventory
  for(int i = 0; i < MAX_ITEMS; i++) {
    player.inventory[i] = -1;
  }
  
  // Initialize NPCs
  for(int i = 0; i < MAX_NPCS; i++) {
    npcs[i].active = 0;
  }
  
  // Initialize items
  for(int i = 0; i < MAX_ITEMS; i++) {
    items[i].active = 0;
  }
  
  // Initialize map
  for(int x = 0; x < MAP_WIDTH; x++) {
    for(int y = 0; y < MAP_HEIGHT; y++) {
      if(x == 0 || x == MAP_WIDTH-1 || y == 0 || y == MAP_HEIGHT-1) {
        gameMap[x][y] = 1; // Wall
      } else {
        gameMap[x][y] = 0; // Floor
      }
    }
  }
  
  // Add some walls to the map
  for(int i = 5; i < 15; i++) {
    gameMap[i][10] = 1;
  }
  
  // Add some NPCs
  createNPC(15, 15, 0); // Friendly NPC
  createNPC(20, 20, 1); // Enemy NPC
  createNPC(30, 10, 1); // Enemy NPC
  
  // Add some items
  createItem(25, 25, 0); // Health potion
  createItem(10, 30, 1); // Weapon
  
  cameraX = player.x - SCREEN_WIDTH/2;
  cameraY = player.y - SCREEN_HEIGHT/2;
  gameState = 1; // Playing state
  gameTimer = 0;
  
  // Play start sound
  playTone(NOTE_C5, 200);
  delay(100);
  playTone(NOTE_E5, 200);
  delay(100);
  playTone(NOTE_G5, 400);
}

void createNPC(int x, int y, int type) {
  for(int i = 0; i < MAX_NPCS; i++) {
    if(!npcs[i].active) {
      npcs[i].x = x;
      npcs[i].y = y;
      npcs[i].health = type == 0 ? 50 : 30; // Friendly: 50 HP, Enemy: 30 HP
      npcs[i].type = type;
      npcs[i].active = 1;
      npcs[i].moveTimer = 0;
      break;
    }
  }
}

void createItem(int x, int y, int type) {
  for(int i = 0; i < MAX_ITEMS; i++) {
    if(!items[i].active) {
      items[i].x = x;
      items[i].y = y;
      items[i].type = type;
      items[i].active = 1;
      break;
    }
  }
}

void loop() {
  updateInput();
  updateGame();
  renderGame();
  
  delay(50); // Frame rate control
  gameTimer++;
}

void updateInput() {
  // Store previous button states
  lastButtonState[0] = currentButtonState[0];
  lastButtonState[1] = currentButtonState[1];
  lastButtonState[2] = currentButtonState[2];
  lastButtonState[3] = currentButtonState[3];
  lastButtonState[4] = currentButtonState[4];
  lastButtonState[5] = currentButtonState[5];
  
  // Read current button states
  currentButtonState[0] = !digitalRead(BUTTON_UP);
  currentButtonState[1] = !digitalRead(BUTTON_DOWN);
  currentButtonState[2] = !digitalRead(BUTTON_LEFT);
  currentButtonState[3] = !digitalRead(BUTTON_RIGHT);
  currentButtonState[4] = !digitalRead(BUTTON_ATTACK);
  currentButtonState[5] = !digitalRead(BUTTON_USE);
}

void updateGame() {
  if(gameState != 1) return; // Only update if playing
  
  // Handle movement
  int newX = player.x;
  int newY = player.y;
  
  if(currentButtonState[0] && !lastButtonState[0]) { // Up pressed
    newY--;
    player.facing = 0;
  }
  if(currentButtonState[1] && !lastButtonState[1]) { // Down pressed
    newY++;
    player.facing = 2;
  }
  if(currentButtonState[2] && !lastButtonState[2]) { // Left pressed
    newX--;
    player.facing = 3;
  }
  if(currentButtonState[3] && !lastButtonState[3]) { // Right pressed
    newX++;
    player.facing = 1;
  }
  
  // Check collision with walls
  if(newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
    if(gameMap[newX][newY] == 0) { // Floor
      player.x = newX;
      player.y = newY;
    }
  }
  
  // Handle attack
  if(currentButtonState[4] && !lastButtonState[4]) { // Attack pressed
    playTone(NOTE_C4, 100);
    // Check for nearby enemies to attack
    for(int i = 0; i < MAX_NPCS; i++) {
      if(npcs[i].active && npcs[i].type == 1) { // Enemy NPC
        int dist = abs(npcs[i].x - player.x) + abs(npcs[i].y - player.y);
        if(dist <= 2) {
          npcs[i].health -= 25;
          if(npcs[i].health <= 0) {
            npcs[i].active = 0;
            player.exp += 10;
            if(player.exp >= player.level * 50) {
              player.level++;
              player.maxHealth += 10;
              player.health = player.maxHealth;
              playTone(NOTE_C5, 100);
              playTone(NOTE_E5, 100);
              playTone(NOTE_G5, 100);
            }
          }
        }
      }
    }
  }
  
  // Handle use
  if(currentButtonState[5] && !lastButtonState[5]) { // Use pressed
    playTone(NOTE_G4, 100);
    // Check for nearby items to collect
    for(int i = 0; i < MAX_ITEMS; i++) {
      if(items[i].active) {
        int dist = abs(items[i].x - player.x) + abs(items[i].y - player.y);
        if(dist <= 1) {
          // Add to inventory
          if(player.inventoryCount < MAX_ITEMS) {
            player.inventory[player.inventoryCount] = items[i].type;
            player.inventoryCount++;
            items[i].active = 0;
            
            // Apply item effect
            if(items[i].type == 0) { // Health potion
              player.health += 20;
              if(player.health > player.maxHealth) player.health = player.maxHealth;
            }
          }
        }
      }
    }
    
    // Check for nearby NPCs to interact
    for(int i = 0; i < MAX_NPCS; i++) {
      if(npcs[i].active && npcs[i].type == 0) { // Friendly NPC
        int dist = abs(npcs[i].x - player.x) + abs(npcs[i].y - player.y);
        if(dist <= 2) {
          // Simple interaction - give player an item
          if(player.inventoryCount < MAX_ITEMS) {
            player.inventory[player.inventoryCount] = 2; // Armor
            player.inventoryCount++;
            playTone(NOTE_E5, 300);
          }
        }
      }
    }
  }
  
  // Update camera position
  cameraX = player.x - SCREEN_WIDTH/2;
  cameraY = player.y - SCREEN_HEIGHT/2;
  
  // Keep camera within bounds
  if(cameraX < 0) cameraX = 0;
  if(cameraY < 0) cameraY = 0;
  if(cameraX > MAP_WIDTH - SCREEN_WIDTH) cameraX = MAP_WIDTH - SCREEN_WIDTH;
  if(cameraY > MAP_HEIGHT - SCREEN_HEIGHT) cameraY = MAP_HEIGHT - SCREEN_HEIGHT;
  
  // Update NPCs
  for(int i = 0; i < MAX_NPCS; i++) {
    if(npcs[i].active) {
      // Simple AI: move randomly every few seconds
      npcs[i].moveTimer++;
      if(npcs[i].moveTimer > 60) { // Move every ~3 seconds
        int dir = random(4);
        int npcNewX = npcs[i].x;
        int npcNewY = npcs[i].y;
        
        switch(dir) {
          case 0: npcNewY--; break; // Up
          case 1: npcNewX++; break; // Right
          case 2: npcNewY++; break; // Down
          case 3: npcNewX--; break; // Left
        }
        
        // Check collision
        if(npcNewX >= 0 && npcNewX < MAP_WIDTH && npcNewY >= 0 && npcNewY < MAP_HEIGHT) {
          if(gameMap[npcNewX][npcNewY] == 0) { // Floor
            npcs[i].x = npcNewX;
            npcs[i].y = npcNewY;
          }
        }
        
        // Reset timer
        npcs[i].moveTimer = 0;
      }
      
      // If NPC is enemy, move toward player occasionally
      if(npcs[i].type == 1) {
        if(random(100) < 10) { // 10% chance each update
          int distX = player.x - npcs[i].x;
          int distY = player.y - npcs[i].y;
          
          if(abs(distX) > abs(distY)) {
            if(distX > 0) npcs[i].x++;
            else npcs[i].x--;
          } else {
            if(distY > 0) npcs[i].y++;
            else npcs[i].y--;
          }
          
          // Check collision with walls after movement
          if(npcs[i].x < 0 || npcs[i].x >= MAP_WIDTH || npcs[i].y < 0 || npcs[i].y >= MAP_HEIGHT || 
             gameMap[npcs[i].x][npcs[i].y] != 0) {
            npcs[i].x = npcs[i].x - (distX > 0 ? 1 : -1);
            npcs[i].y = npcs[i].y - (distY > 0 ? 1 : -1);
          }
          
          // Check if NPC is close to player (attack range)
          int dist = abs(npcs[i].x - player.x) + abs(npcs[i].y - player.y);
          if(dist <= 1) {
            player.health -= 5;
            if(player.health <= 0) {
              gameState = 2; // Game over
              playTone(NOTE_C4, 500);
            }
          }
        }
      }
    }
  }
  
  // Background music (simple melody)
  if(gameTimer % 300 == 0) { // Every ~15 seconds
    playBackgroundMusic();
  }
}

void renderGame() {
  display.clearDisplay();
  
  if(gameState == 1) { // Playing
    // Draw map
    drawMap();
    
    // Draw items
    for(int i = 0; i < MAX_ITEMS; i++) {
      if(items[i].active) {
        int screenX = items[i].x - cameraX;
        int screenY = items[i].y - cameraY;
        
        if(screenX >= 0 && screenX < SCREEN_WIDTH && screenY >= 0 && screenY < SCREEN_HEIGHT) {
          // Draw item sprite
          drawSprite(screenX, screenY, itemSprite, 2, 2);
        }
      }
    }
    
    // Draw NPCs
    for(int i = 0; i < MAX_NPCS; i++) {
      if(npcs[i].active) {
        int screenX = npcs[i].x - cameraX;
        int screenY = npcs[i].y - cameraY;
        
        if(screenX >= 0 && screenX < SCREEN_WIDTH && screenY >= 0 && screenY < SCREEN_HEIGHT) {
          if(npcs[i].type == 0) {
            drawSprite(screenX, screenY, npcSprite, 4, 4);
          } else {
            drawSprite(screenX, screenY, enemySprite, 4, 4);
          }
        }
      }
    }
    
    // Draw player
    int playerScreenX = player.x - cameraX;
    int playerScreenY = player.y - cameraY;
    drawSprite(playerScreenX, playerScreenY, playerSprite, 4, 4);
    
    // Draw UI
    drawUI();
  } else if(gameState == 2) { // Game over
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(30, 20);
    display.println("GAME OVER");
    display.setCursor(10, 35);
    display.println("Press reset to play again");
  }
  
  display.display();
}

void drawMap() {
  for(int x = 0; x < SCREEN_WIDTH; x++) {
    for(int y = 0; y < SCREEN_HEIGHT; y++) {
      int mapX = x + cameraX;
      int mapY = y + cameraY;
      
      if(mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
        if(gameMap[mapX][mapY] == 1) { // Wall
          display.drawPixel(x, y, SSD1306_WHITE);
        }
      }
    }
  }
}

void drawSprite(int x, int y, const unsigned char* sprite, int width, int height) {
  for(int py = 0; py < height; py++) {
    for(int px = 0; px < width; px++) {
      byte b = pgm_read_byte(&sprite[py]);
      if(b & (1 << (width-1-px))) {
        display.drawPixel(x+px, y+py, SSD1306_WHITE);
      }
    }
  }
}

void drawUI() {
  // Draw health bar
  display.drawRect(0, 0, 50, 8, SSD1306_WHITE);
  int healthWidth = (player.health * 48) / player.maxHealth;
  display.fillRect(1, 1, healthWidth, 6, SSD1306_WHITE);
  
  // Draw level
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(55, 1);
  display.print("Lvl: ");
  display.print(player.level);
  
  // Draw EXP bar
  display.drawRect(0, SCREEN_HEIGHT-10, 50, 8, SSD1306_WHITE);
  int expPercent = (player.exp % (player.level * 50)) * 48 / (player.level * 50);
  display.fillRect(1, SCREEN_HEIGHT-9, expPercent, 6, SSD1306_WHITE);
  
  // Draw inventory count
  display.setCursor(55, SCREEN_HEIGHT-9);
  display.print("Items: ");
  display.print(player.inventoryCount);
}

void playTone(int frequency, int duration) {
  tone(BUZZER_PIN, frequency);
  delay(duration);
  noTone(BUZZER_PIN);
  delay(10);
}

void playBackgroundMusic() {
  // Simple background melody
  playTone(NOTE_C4, 200);
  playTone(NOTE_E4, 200);
  playTone(NOTE_G4, 200);
  playTone(NOTE_C5, 400);
}