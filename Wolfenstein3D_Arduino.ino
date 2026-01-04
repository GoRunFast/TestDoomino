/*
 * Wolfenstein 3D-style Engine for ATmega328P (Arduino Uno)
 * 
 * Constraints: 32KB Flash, 2KB RAM, 16MHz
 * Display: SSD1306 (128x64) via I2C
 */

#include <Wire.h>
#include <avr/pgmspace.h>
#include <avr/io.h>
#include <avr/interrupt.h>

// Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define MAP_WIDTH 16
#define MAP_HEIGHT 16
#define FOV 60
#define RESOLUTION 2  // Draw every 2nd column to save CPU

// Fixed point arithmetic (8.8 format)
#define FIXED_SHIFT 8
#define FIXED_SCALE 256
#define FIXED_MASK 0xFF

// Pin definitions
#define PIN_SPEAKER1 3
#define PIN_SPEAKER2 5
#define PIN_FWD 2
#define PIN_BACK 4
#define PIN_LEFT 6
#define PIN_RIGHT 7
#define PIN_FIRE 8
#define PIN_PREV_W 9
#define PIN_NEXT_W 10
#define PIN_USE 11

// Game constants
#define PLAYER_SPEED 2
#define ROTATION_SPEED 3
#define MAX_SPRITES 10

// Fixed point math macros
#define FIX(x) ((int16_t)((x) * FIXED_SCALE))
#define INT(x) ((x) >> FIXED_SHIFT)
#define FLOAT(x) ((float)(x) / FIXED_SCALE)

// Game structures
struct Vector2 {
  int16_t x, y;
};

struct Player {
  Vector2 pos;
  int16_t dir;  // Angle in degrees
  int16_t planeX, planeY;  // Camera plane
  uint8_t weapon;
  uint8_t health;
};

struct Sprite {
  Vector2 pos;
  uint8_t type;  // 0=enemy, 1=item, 2=weapon
  uint8_t active;
};

struct GameState {
  Player player;
  uint8_t map[MAP_WIDTH * MAP_HEIGHT];
  Sprite sprites[MAX_SPRITES];
  uint8_t numSprites;
  uint32_t frameCount;
  uint32_t lastFrameTime;
  uint8_t frameRate;
  uint8_t gameRunning;
};

// Global game state
GameState g_state;

// Lookup tables in PROGMEM
const int16_t PROGMEM sinTable[360] = {
  #define DTOR(x) (int16_t)(sin((x) * 3.14159265359 / 180.0) * FIXED_SCALE)
  DTOR(0), DTOR(1), DTOR(2), DTOR(3), DTOR(4), DTOR(5), DTOR(6), DTOR(7), DTOR(8), DTOR(9),
  DTOR(10), DTOR(11), DTOR(12), DTOR(13), DTOR(14), DTOR(15), DTOR(16), DTOR(17), DTOR(18), DTOR(19),
  DTOR(20), DTOR(21), DTOR(22), DTOR(23), DTOR(24), DTOR(25), DTOR(26), DTOR(27), DTOR(28), DTOR(29),
  DTOR(30), DTOR(31), DTOR(32), DTOR(33), DTOR(34), DTOR(35), DTOR(36), DTOR(37), DTOR(38), DTOR(39),
  DTOR(40), DTOR(41), DTOR(42), DTOR(43), DTOR(44), DTOR(45), DTOR(46), DTOR(47), DTOR(48), DTOR(49),
  DTOR(50), DTOR(51), DTOR(52), DTOR(53), DTOR(54), DTOR(55), DTOR(56), DTOR(57), DTOR(58), DTOR(59),
  DTOR(60), DTOR(61), DTOR(62), DTOR(63), DTOR(64), DTOR(65), DTOR(66), DTOR(67), DTOR(68), DTOR(69),
  DTOR(70), DTOR(71), DTOR(72), DTOR(73), DTOR(74), DTOR(75), DTOR(76), DTOR(77), DTOR(78), DTOR(79),
  DTOR(80), DTOR(81), DTOR(82), DTOR(83), DTOR(84), DTOR(85), DTOR(86), DTOR(87), DTOR(88), DTOR(89),
  DTOR(90), DTOR(91), DTOR(92), DTOR(93), DTOR(94), DTOR(95), DTOR(96), DTOR(97), DTOR(98), DTOR(99),
  DTOR(100), DTOR(101), DTOR(102), DTOR(103), DTOR(104), DTOR(105), DTOR(106), DTOR(107), DTOR(108), DTOR(109),
  DTOR(110), DTOR(111), DTOR(112), DTOR(113), DTOR(114), DTOR(115), DTOR(116), DTOR(117), DTOR(118), DTOR(119),
  DTOR(120), DTOR(121), DTOR(122), DTOR(123), DTOR(124), DTOR(125), DTOR(126), DTOR(127), DTOR(128), DTOR(129),
  DTOR(130), DTOR(131), DTOR(132), DTOR(133), DTOR(134), DTOR(135), DTOR(136), DTOR(137), DTOR(138), DTOR(139),
  DTOR(140), DTOR(141), DTOR(142), DTOR(143), DTOR(144), DTOR(145), DTOR(146), DTOR(147), DTOR(148), DTOR(149),
  DTOR(150), DTOR(151), DTOR(152), DTOR(153), DTOR(154), DTOR(155), DTOR(156), DTOR(157), DTOR(158), DTOR(159),
  DTOR(160), DTOR(161), DTOR(162), DTOR(163), DTOR(164), DTOR(165), DTOR(166), DTOR(167), DTOR(168), DTOR(169),
  DTOR(170), DTOR(171), DTOR(172), DTOR(173), DTOR(174), DTOR(175), DTOR(176), DTOR(177), DTOR(178), DTOR(179),
  DTOR(180), DTOR(181), DTOR(182), DTOR(183), DTOR(184), DTOR(185), DTOR(186), DTOR(187), DTOR(188), DTOR(189),
  DTOR(190), DTOR(191), DTOR(192), DTOR(193), DTOR(194), DTOR(195), DTOR(196), DTOR(197), DTOR(198), DTOR(199),
  DTOR(200), DTOR(201), DTOR(202), DTOR(203), DTOR(204), DTOR(205), DTOR(206), DTOR(207), DTOR(208), DTOR(209),
  DTOR(210), DTOR(211), DTOR(212), DTOR(213), DTOR(214), DTOR(215), DTOR(216), DTOR(217), DTOR(218), DTOR(219),
  DTOR(220), DTOR(221), DTOR(222), DTOR(223), DTOR(224), DTOR(225), DTOR(226), DTOR(227), DTOR(228), DTOR(229),
  DTOR(230), DTOR(231), DTOR(232), DTOR(233), DTOR(234), DTOR(235), DTOR(236), DTOR(237), DTOR(238), DTOR(239),
  DTOR(240), DTOR(241), DTOR(242), DTOR(243), DTOR(244), DTOR(245), DTOR(246), DTOR(247), DTOR(248), DTOR(249),
  DTOR(250), DTOR(251), DTOR(252), DTOR(253), DTOR(254), DTOR(255), DTOR(256), DTOR(257), DTOR(258), DTOR(259),
  DTOR(260), DTOR(261), DTOR(262), DTOR(263), DTOR(264), DTOR(265), DTOR(266), DTOR(267), DTOR(268), DTOR(269),
  DTOR(270), DTOR(271), DTOR(272), DTOR(273), DTOR(274), DTOR(275), DTOR(276), DTOR(277), DTOR(278), DTOR(279),
  DTOR(280), DTOR(281), DTOR(282), DTOR(283), DTOR(284), DTOR(285), DTOR(286), DTOR(287), DTOR(288), DTOR(289),
  DTOR(290), DTOR(291), DTOR(292), DTOR(293), DTOR(294), DTOR(295), DTOR(296), DTOR(297), DTOR(298), DTOR(299),
  DTOR(300), DTOR(301), DTOR(302), DTOR(303), DTOR(304), DTOR(305), DTOR(306), DTOR(307), DTOR(308), DTOR(309),
  DTOR(310), DTOR(311), DTOR(312), DTOR(313), DTOR(314), DTOR(315), DTOR(316), DTOR(317), DTOR(318), DTOR(319),
  DTOR(320), DTOR(321), DTOR(322), DTOR(323), DTOR(324), DTOR(325), DTOR(326), DTOR(327), DTOR(328), DTOR(329),
  DTOR(330), DTOR(331), DTOR(332), DTOR(333), DTOR(334), DTOR(335), DTOR(336), DTOR(337), DTOR(338), DTOR(339),
  DTOR(340), DTOR(341), DTOR(342), DTOR(343), DTOR(344), DTOR(345), DTOR(346), DTOR(347), DTOR(348), DTOR(349),
  DTOR(350), DTOR(351), DTOR(352), DTOR(353), DTOR(354), DTOR(355), DTOR(356), DTOR(357), DTOR(358), DTOR(359)
};

const int16_t PROGMEM cosTable[360] = {
  #define CTOR(x) (int16_t)(cos((x) * 3.14159265359 / 180.0) * FIXED_SCALE)
  CTOR(0), CTOR(1), CTOR(2), CTOR(3), CTOR(4), CTOR(5), CTOR(6), CTOR(7), CTOR(8), CTOR(9),
  CTOR(10), CTOR(11), CTOR(12), CTOR(13), CTOR(14), CTOR(15), CTOR(16), CTOR(17), CTOR(18), CTOR(19),
  CTOR(20), CTOR(21), CTOR(22), CTOR(23), CTOR(24), CTOR(25), CTOR(26), CTOR(27), CTOR(28), CTOR(29),
  CTOR(30), CTOR(31), CTOR(32), CTOR(33), CTOR(34), CTOR(35), CTOR(36), CTOR(37), CTOR(38), CTOR(39),
  CTOR(40), CTOR(41), CTOR(42), CTOR(43), CTOR(44), CTOR(45), CTOR(46), CTOR(47), CTOR(48), CTOR(49),
  CTOR(50), CTOR(51), CTOR(52), CTOR(53), CTOR(54), CTOR(55), CTOR(56), CTOR(57), CTOR(58), CTOR(59),
  CTOR(60), CTOR(61), CTOR(62), CTOR(63), CTOR(64), CTOR(65), CTOR(66), CTOR(67), CTOR(68), CTOR(69),
  CTOR(70), CTOR(71), CTOR(72), CTOR(73), CTOR(74), CTOR(75), CTOR(76), CTOR(77), CTOR(78), CTOR(79),
  CTOR(80), CTOR(81), CTOR(82), CTOR(83), CTOR(84), CTOR(85), CTOR(86), CTOR(87), CTOR(88), CTOR(89),
  CTOR(90), CTOR(91), CTOR(92), CTOR(93), CTOR(94), CTOR(95), CTOR(96), CTOR(97), CTOR(98), CTOR(99),
  CTOR(100), CTOR(101), CTOR(102), CTOR(103), CTOR(104), CTOR(105), CTOR(106), CTOR(107), CTOR(108), CTOR(109),
  CTOR(110), CTOR(111), CTOR(112), CTOR(113), CTOR(114), CTOR(115), CTOR(116), CTOR(117), CTOR(118), CTOR(119),
  CTOR(120), CTOR(121), CTOR(122), CTOR(123), CTOR(124), CTOR(125), CTOR(126), CTOR(127), CTOR(128), CTOR(129),
  CTOR(130), CTOR(131), CTOR(132), CTOR(133), CTOR(134), CTOR(135), CTOR(136), CTOR(137), CTOR(138), CTOR(139),
  CTOR(140), CTOR(141), CTOR(142), CTOR(143), CTOR(144), CTOR(145), CTOR(146), CTOR(147), CTOR(148), CTOR(149),
  CTOR(150), CTOR(151), CTOR(152), CTOR(153), CTOR(154), CTOR(155), CTOR(156), CTOR(157), CTOR(158), CTOR(159),
  CTOR(160), CTOR(161), CTOR(162), CTOR(163), CTOR(164), CTOR(165), CTOR(166), CTOR(167), CTOR(168), CTOR(169),
  CTOR(170), CTOR(171), CTOR(172), CTOR(173), CTOR(174), CTOR(175), CTOR(176), CTOR(177), CTOR(178), CTOR(179),
  CTOR(180), CTOR(181), CTOR(182), CTOR(183), CTOR(184), CTOR(185), CTOR(186), CTOR(187), CTOR(188), CTOR(189),
  CTOR(190), CTOR(191), CTOR(192), CTOR(193), CTOR(194), CTOR(195), CTOR(196), CTOR(197), CTOR(198), CTOR(199),
  CTOR(200), CTOR(201), CTOR(202), CTOR(203), CTOR(204), CTOR(205), CTOR(206), CTOR(207), CTOR(208), CTOR(209),
  CTOR(210), CTOR(211), CTOR(212), CTOR(213), CTOR(214), CTOR(215), CTOR(216), CTOR(217), CTOR(218), CTOR(219),
  CTOR(220), CTOR(221), CTOR(222), CTOR(223), CTOR(224), CTOR(225), CTOR(226), CTOR(227), CTOR(228), CTOR(229),
  CTOR(230), CTOR(231), CTOR(232), CTOR(233), CTOR(234), CTOR(235), CTOR(236), CTOR(237), CTOR(238), CTOR(239),
  CTOR(240), CTOR(241), CTOR(242), CTOR(243), CTOR(244), CTOR(245), CTOR(246), CTOR(247), CTOR(248), CTOR(249),
  CTOR(250), CTOR(251), CTOR(252), CTOR(253), CTOR(254), CTOR(255), CTOR(256), CTOR(257), CTOR(258), CTOR(259),
  CTOR(260), CTOR(261), CTOR(262), CTOR(263), CTOR(264), CTOR(265), CTOR(266), CTOR(267), CTOR(268), CTOR(269),
  CTOR(270), CTOR(271), CTOR(272), CTOR(273), CTOR(274), CTOR(275), CTOR(276), CTOR(277), CTOR(278), CTOR(279),
  CTOR(280), CTOR(281), CTOR(282), CTOR(283), CTOR(284), CTOR(285), CTOR(286), CTOR(287), CTOR(288), CTOR(289),
  CTOR(290), CTOR(291), CTOR(292), CTOR(293), CTOR(294), CTOR(295), CTOR(296), CTOR(297), CTOR(298), CTOR(299),
  CTOR(300), CTOR(301), CTOR(302), CTOR(303), CTOR(304), CTOR(305), CTOR(306), CTOR(307), CTOR(308), CTOR(309),
  CTOR(310), CTOR(311), CTOR(312), CTOR(313), CTOR(314), CTOR(315), CTOR(316), CTOR(317), CTOR(318), CTOR(319),
  CTOR(320), CTOR(321), CTOR(322), CTOR(323), CTOR(324), CTOR(325), CTOR(326), CTOR(327), CTOR(328), CTOR(329),
  CTOR(330), CTOR(331), CTOR(332), CTOR(333), CTOR(334), CTOR(335), CTOR(336), CTOR(337), CTOR(338), CTOR(339),
  CTOR(340), CTOR(341), CTOR(342), CTOR(343), CTOR(344), CTOR(345), CTOR(346), CTOR(347), CTOR(348), CTOR(349),
  CTOR(350), CTOR(351), CTOR(352), CTOR(353), CTOR(354), CTOR(355), CTOR(356), CTOR(357), CTOR(358), CTOR(359)
};

// Texture patterns (dithered patterns)
const uint8_t PROGMEM wallTextures[4][8] = {
  {0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA}, // Checkerboard
  {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00}, // Horizontal stripes
  {0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0}, // Vertical stripes
  {0x88, 0x22, 0x88, 0x22, 0x88, 0x22, 0x88, 0x22}  // Diagonal pattern
};

// Sprite bitmaps (8x8)
const uint8_t PROGMEM playerSprite[8] = {0x00, 0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x18, 0x00};
const uint8_t PROGMEM enemySprite[8] = {0x3C, 0x42, 0x99, 0xBD, 0xBD, 0x99, 0x42, 0x3C};
const uint8_t PROGMEM itemSprite[8] = {0x00, 0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x18, 0x00};

// Z-buffer for depth
uint16_t zBuffer[SCREEN_WIDTH / RESOLUTION];

// SSD1306 I2C communication
#define SSD1306_ADDR 0x3C
#define SSD1306_SETCONTRAST 0x81
#define SSD1306_DISPLAYALLON_RESUME 0xA4
#define SSD1306_DISPLAYON 0xAF
#define SSD1306_DISPLAYOFF 0xAE
#define SSD1306_SETDISPLAYOFFSET 0xD3
#define SSD1306_SETCOMPINS 0xDA
#define SSD1306_SETVCOMDETECT 0xDB
#define SSD1306_SETDISPLAYCLOCKDIV 0xD5
#define SSD1306_SETPRECHARGE 0xD9
#define SSD1306_SETMULTIPLEX 0xA8
#define SSD1306_SETLOWCOLUMN 0x00
#define SSD1306_SETHIGHCOLUMN 0x10
#define SSD1306_SETSTARTLINE 0x40
#define SSD1306_MEMORYMODE 0x20
#define SSD1306_COLUMNADDR 0x21
#define SSD1306_PAGEADDR   0x22
#define SSD1306_COMSCANINC 0xC0
#define SSD1306_COMSCANDEC 0xC8
#define SSD1306_SEGREMAP 0xA0
#define SSD1306_CHARGEPUMP 0x8D

// Frame buffer (for faster rendering)
uint8_t frameBuffer[SCREEN_HEIGHT * SCREEN_WIDTH / 8];

// Function prototypes
void ssd1306_init();
void ssd1306_command(uint8_t cmd);
void ssd1306_data(uint8_t data);
void ssd1306_set_pixel(uint8_t x, uint8_t y, uint8_t color);
void ssd1306_display();
void init_game();
void handle_input();
void update_player();
void update_sprites();
void render();
void render_walls();
void render_sprites();
void draw_line_v(uint8_t x, uint8_t y0, uint8_t y1, uint8_t color);
void draw_sprite(uint8_t x, uint8_t y, const uint8_t* sprite);
int16_t get_sin(int16_t angle);
int16_t get_cos(int16_t angle);
void audio_setup();
void play_sound(uint8_t pin, uint16_t frequency, uint16_t duration);

void setup() {
  // Initialize pins
  pinMode(PIN_FWD, INPUT_PULLUP);
  pinMode(PIN_BACK, INPUT_PULLUP);
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_RIGHT, INPUT_PULLUP);
  pinMode(PIN_FIRE, INPUT_PULLUP);
  pinMode(PIN_PREV_W, INPUT_PULLUP);
  pinMode(PIN_NEXT_W, INPUT_PULLUP);
  pinMode(PIN_USE, INPUT_PULLUP);
  
  // Initialize display
  Wire.begin();
  ssd1306_init();
  
  // Initialize audio
  audio_setup();
  
  // Initialize game
  init_game();
  
  // Set up frame timing
  g_state.lastFrameTime = millis();
}

void loop() {
  uint32_t currentTime = millis();
  
  // Target 20 FPS (50ms per frame)
  if (currentTime - g_state.lastFrameTime >= 50) {
    handle_input();
    update_player();
    update_sprites();
    render();
    
    // Calculate frame rate
    g_state.frameCount++;
    if (currentTime - g_state.lastFrameTime > 0) {
      g_state.frameRate = 1000 / (currentTime - g_state.lastFrameTime);
    }
    
    g_state.lastFrameTime = currentTime;
  } else {
    // Small delay to prevent excessive CPU usage
    delay(1);
  }
}

void ssd1306_init() {
  // Initialize SSD1306
  ssd1306_command(SSD1306_DISPLAYOFF);
  ssd1306_command(SSD1306_SETDISPLAYCLOCKDIV);
  ssd1306_command(0x80);
  ssd1306_command(SSD1306_SETMULTIPLEX);
  ssd1306_command(0x3F);
  ssd1306_command(SSD1306_SETDISPLAYOFFSET);
  ssd1306_command(0x00);
  ssd1306_command(SSD1306_SETSTARTLINE | 0x00);
  ssd1306_command(SSD1306_CHARGEPUMP);
  ssd1306_command(0x14);
  ssd1306_command(SSD1306_MEMORYMODE);
  ssd1306_command(0x00);
  ssd1306_command(SSD1306_SEGREMAP | 0x01);
  ssd1306_command(SSD1306_COMSCANDEC);
  ssd1306_command(SSD1306_SETCOMPINS);
  ssd1306_command(0x12);
  ssd1306_command(SSD1306_SETCONTRAST);
  ssd1306_command(0xCF);
  ssd1306_command(SSD1306_SETPRECHARGE);
  ssd1306_command(0xF1);
  ssd1306_command(SSD1306_SETVCOMDETECT);
  ssd1306_command(0x40);
  ssd1306_command(SSD1306_DISPLAYALLON_RESUME);
  ssd1306_command(SSD1306_DISPLAYON);
}

void ssd1306_command(uint8_t cmd) {
  Wire.beginTransmission(SSD1306_ADDR);
  Wire.write(0x00);  // Co = 0, DC = 0
  Wire.write(cmd);
  Wire.endTransmission();
}

void ssd1306_data(uint8_t data) {
  Wire.beginTransmission(SSD1306_ADDR);
  Wire.write(0x40);  // Co = 0, DC = 1
  Wire.write(data);
  Wire.endTransmission();
}

void ssd1306_set_pixel(uint8_t x, uint8_t y, uint8_t color) {
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) return;
  
  uint16_t index = x + (y / 8) * SCREEN_WIDTH;
  uint8_t bit = y % 8;
  
  if (color) {
    frameBuffer[index] |= (1 << bit);
  } else {
    frameBuffer[index] &= ~(1 << bit);
  }
}

void ssd1306_display() {
  ssd1306_command(SSD1306_COLUMNADDR);
  ssd1306_command(0);   // Column start address
  ssd1306_command(SCREEN_WIDTH - 1); // Column end address
  
  ssd1306_command(SSD1306_PAGEADDR);
  ssd1306_command(0); // Page start address
  ssd1306_command(7); // Page end address (8 pages for 64 rows)
  
  for (uint16_t i = 0; i < sizeof(frameBuffer); i++) {
    ssd1306_data(frameBuffer[i]);
  }
}

void init_game() {
  // Initialize player
  g_state.player.pos.x = FIX(1.5);
  g_state.player.pos.y = FIX(1.5);
  g_state.player.dir = 0;  // Facing east
  
  // Initialize camera plane
  g_state.player.planeX = get_cos(g_state.player.dir) >> 1;
  g_state.player.planeY = get_sin(g_state.player.dir) >> 1;
  
  g_state.player.weapon = 0;
  g_state.player.health = 100;
  
  // Initialize map (simple maze)
  for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
    if (i < MAP_WIDTH || i >= MAP_WIDTH * (MAP_HEIGHT - 1) || 
        i % MAP_WIDTH == 0 || i % MAP_WIDTH == MAP_WIDTH - 1) {
      g_state.map[i] = 1;  // Wall
    } else {
      g_state.map[i] = 0;  // Empty space
    }
  }
  
  // Add some internal walls
  g_state.map[5 + 5 * MAP_WIDTH] = 1;
  g_state.map[6 + 5 * MAP_WIDTH] = 1;
  g_state.map[7 + 5 * MAP_WIDTH] = 1;
  g_state.map[5 + 6 * MAP_WIDTH] = 1;
  g_state.map[7 + 6 * MAP_WIDTH] = 1;
  g_state.map[5 + 7 * MAP_WIDTH] = 1;
  g_state.map[6 + 7 * MAP_WIDTH] = 1;
  g_state.map[7 + 7 * MAP_WIDTH] = 1;
  
  // Initialize sprites
  g_state.numSprites = 3;
  g_state.sprites[0].pos.x = FIX(5);
  g_state.sprites[0].pos.y = FIX(5);
  g_state.sprites[0].type = 0;  // Enemy
  g_state.sprites[0].active = 1;
  
  g_state.sprites[1].pos.x = FIX(8);
  g_state.sprites[1].pos.y = FIX(8);
  g_state.sprites[1].type = 1;  // Item
  g_state.sprites[1].active = 1;
  
  g_state.sprites[2].pos.x = FIX(3);
  g_state.sprites[2].pos.y = FIX(10);
  g_state.sprites[2].type = 0;  // Enemy
  g_state.sprites[2].active = 1;
  
  g_state.gameRunning = 1;
  g_state.frameCount = 0;
}

void handle_input() {
  // Rotation
  if (digitalRead(PIN_LEFT) == LOW) {
    g_state.player.dir -= ROTATION_SPEED;
    if (g_state.player.dir < 0) g_state.player.dir += 360;
  }
  if (digitalRead(PIN_RIGHT) == LOW) {
    g_state.player.dir += ROTATION_SPEED;
    if (g_state.player.dir >= 360) g_state.player.dir -= 360;
  }
  
  // Movement
  int16_t moveX = 0, moveY = 0;
  
  if (digitalRead(PIN_FWD) == LOW) {
    moveX += get_cos(g_state.player.dir) * PLAYER_SPEED / FIXED_SCALE;
    moveY += get_sin(g_state.player.dir) * PLAYER_SPEED / FIXED_SCALE;
  }
  if (digitalRead(PIN_BACK) == LOW) {
    moveX -= get_cos(g_state.player.dir) * PLAYER_SPEED / FIXED_SCALE;
    moveY -= get_sin(g_state.player.dir) * PLAYER_SPEED / FIXED_SCALE;
  }
  
  // Strafe left/right would require perpendicular vector
  // For now, just use simple forward/back movement
  
  // Check collision before moving
  int16_t newX = g_state.player.pos.x + moveX;
  int16_t newY = g_state.player.pos.y + moveY;
  
  int16_t mapX = INT(newX);
  int16_t mapY = INT(newY);
  
  if (mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
    if (g_state.map[mapX + mapY * MAP_WIDTH] == 0) {  // No wall
      g_state.player.pos.x = newX;
      g_state.player.pos.y = newY;
    }
  }
  
  // Weapon switching
  if (digitalRead(PIN_NEXT_W) == LOW) {
    g_state.player.weapon = (g_state.player.weapon + 1) % 3;
    delay(200);  // Debounce
  }
  if (digitalRead(PIN_PREV_W) == LOW) {
    g_state.player.weapon = (g_state.player.weapon + 2) % 3;  // Add 2 to go back
    delay(200);  // Debounce
  }
  
  // Fire
  if (digitalRead(PIN_FIRE) == LOW) {
    play_sound(PIN_SPEAKER2, 1000, 50);
    delay(100);  // Debounce
  }
  
  // Update camera plane based on direction
  g_state.player.planeX = get_cos(g_state.player.dir) >> 1;
  g_state.player.planeY = get_sin(g_state.player.dir) >> 1;
}

void update_player() {
  // Player updates happen in handle_input for immediate response
}

void update_sprites() {
  for (uint8_t i = 0; i < g_state.numSprites; i++) {
    if (!g_state.sprites[i].active) continue;
    
    // Simple AI: if enemy, move toward player
    if (g_state.sprites[i].type == 0) {  // Enemy
      int16_t dx = g_state.player.pos.x - g_state.sprites[i].pos.x;
      int16_t dy = g_state.player.pos.y - g_state.sprites[i].pos.y;
      
      // Normalize and move toward player
      int16_t dist = abs(dx) + abs(dy);  // Manhattan distance
      if (dist > FIX(0.5)) {  // If not too close
        if (abs(dx) > abs(dy)) {
          g_state.sprites[i].pos.x += (dx > 0) ? FIX(0.05) : FIX(-0.05);
        } else {
          g_state.sprites[i].pos.y += (dy > 0) ? FIX(0.05) : FIX(-0.05);
        }
        
        // Check for collision with walls
        int16_t mapX = INT(g_state.sprites[i].pos.x);
        int16_t mapY = INT(g_state.sprites[i].pos.y);
        
        if (mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
          if (g_state.map[mapX + mapY * MAP_WIDTH] != 0) {  // Wall
            // Revert position
            if (abs(dx) > abs(dy)) {
              g_state.sprites[i].pos.x -= (dx > 0) ? FIX(0.05) : FIX(-0.05);
            } else {
              g_state.sprites[i].pos.y -= (dy > 0) ? FIX(0.05) : FIX(-0.05);
            }
          }
        }
      }
    }
  }
}

void render() {
  // Clear frame buffer
  memset(frameBuffer, 0, sizeof(frameBuffer));
  
  // Render walls
  render_walls();
  
  // Render sprites
  render_sprites();
  
  // Display frame
  ssd1306_display();
}

void render_walls() {
  // Raycasting implementation
  for (uint8_t x = 0; x < SCREEN_WIDTH; x += RESOLUTION) {
    // Calculate ray position and direction
    int16_t cameraX = (x << FIXED_SHIFT) / (SCREEN_WIDTH >> 1) - FIXED_SCALE;  // x-coordinate in camera space
    int16_t rayDirX = get_cos(g_state.player.dir) + (get_cos(g_state.player.dir + 90) * cameraX) / FIXED_SCALE;
    int16_t rayDirY = get_sin(g_state.player.dir) + (get_sin(g_state.player.dir + 90) * cameraX) / FIXED_SCALE;
    
    // Which box of the map we're in
    int16_t mapX = INT(g_state.player.pos.x);
    int16_t mapY = INT(g_state.player.pos.y);
    
    // Length of ray from current position to next x or y-side
    int16_t sideDistX, sideDistY;
    
    // Length of ray from one side to next in map
    int16_t deltaDistX = abs(FIXED_SCALE * FIXED_SCALE / rayDirX);
    int16_t deltaDistY = abs(FIXED_SCALE * FIXED_SCALE / rayDirY);
    int16_t perpWallDist;
    
    // Direction to step in x or y direction (either +1 or -1)
    int8_t stepX, stepY;
    
    uint8_t hit = 0;  // Was there a wall hit?
    uint8_t side;     // Was a NS or a EW wall hit?
    
    // Calculate step and initial sideDist
    if (rayDirX < 0) {
      stepX = -1;
      sideDistX = ((g_state.player.pos.x - (mapX << FIXED_SHIFT)) * FIXED_SCALE) / -rayDirX;
    } else {
      stepX = 1;
      sideDistX = (((mapX + 1) << FIXED_SHIFT) - g_state.player.pos.x) * FIXED_SCALE / rayDirX;
    }
    if (rayDirY < 0) {
      stepY = -1;
      sideDistY = ((g_state.player.pos.y - (mapY << FIXED_SHIFT)) * FIXED_SCALE) / -rayDirY;
    } else {
      stepY = 1;
      sideDistY = (((mapY + 1) << FIXED_SHIFT) - g_state.player.pos.y) * FIXED_SCALE / rayDirY;
    }
    
    // Perform DDA
    while (hit == 0) {
      // Jump to next map square, either in x-direction, or in y-direction
      if (sideDistX < sideDistY) {
        sideDistX += deltaDistX;
        mapX += stepX;
        side = 0;
      } else {
        sideDistY += deltaDistY;
        mapY += stepY;
        side = 1;
      }
      
      // Check if ray has hit a wall
      if (mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
        if (g_state.map[mapX + mapY * MAP_WIDTH] > 0) hit = 1;
      } else {
        hit = 1;  // Out of bounds
      }
    }
    
    // Calculate distance projected on camera direction
    if (side == 0) {
      perpWallDist = (mapX - g_state.player.pos.x / FIXED_SCALE + (1 - stepX) / 2) * FIXED_SCALE / rayDirX;
    } else {
      perpWallDist = (mapY - g_state.player.pos.y / FIXED_SCALE + (1 - stepY) / 2) * FIXED_SCALE / rayDirY;
    }
    
    // Calculate height of line to draw on screen
    int16_t lineHeight = abs((SCREEN_HEIGHT << FIXED_SHIFT) / perpWallDist);
    
    // Calculate lowest and highest pixel to fill in current stripe
    int16_t drawStart = (-lineHeight + SCREEN_HEIGHT) >> 1;
    if (drawStart < 0) drawStart = 0;
    int16_t drawEnd = (lineHeight + SCREEN_HEIGHT) >> 1;
    if (drawEnd >= SCREEN_HEIGHT) drawEnd = SCREEN_HEIGHT - 1;
    
    // Store distance in Z-buffer for sprite rendering
    zBuffer[x / RESOLUTION] = perpWallDist;
    
    // Choose wall color based on side and texture
    uint8_t color = (side == 1) ? 1 : 1;  // Just use white for now
    
    // Draw the walls with dithered patterns
    uint8_t texNum = g_state.map[mapX + mapY * MAP_WIDTH] - 1;
    if (texNum > 3) texNum = 0;  // Safety check
    
    // Get texture coordinate
    uint8_t texX = 0;
    if (side == 0) {
      texX = INT(g_state.player.pos.y + perpWallDist * rayDirY) & 7;
    } else {
      texX = INT(g_state.player.pos.x + perpWallDist * rayDirX) & 7;
    }
    
    // Draw the wall slice
    for (int16_t y = drawStart; y < drawEnd; y++) {
      uint8_t ditherPattern = pgm_read_byte(&wallTextures[texNum][y & 7]);
      uint8_t pixelColor = (ditherPattern >> texX) & 1;
      ssd1306_set_pixel(x, y, pixelColor);
    }
  }
  
  // Draw floor and ceiling
  for (uint8_t x = 0; x < SCREEN_WIDTH; x++) {
    // Ceiling (top part of screen)
    for (uint8_t y = 0; y < SCREEN_HEIGHT/2; y++) {
      if (y & 1) {  // Simple dithering
        ssd1306_set_pixel(x, y, 1);
      }
    }
    
    // Floor (bottom part of screen)
    for (uint8_t y = SCREEN_HEIGHT/2; y < SCREEN_HEIGHT; y++) {
      if ((x + y) & 1) {  // Checkerboard pattern
        ssd1306_set_pixel(x, y, 1);
      }
    }
  }
}

void render_sprites() {
  // For each sprite
  for (uint8_t i = 0; i < g_state.numSprites; i++) {
    if (!g_state.sprites[i].active) continue;
    
    // Translate sprite position to relative to camera
    int16_t spriteX = g_state.sprites[i].pos.x - g_state.player.pos.x;
    int16_t spriteY = g_state.sprites[i].pos.y - g_state.player.pos.y;
    
    // Transform sprite with the inverse camera matrix
    // [ planeX   dirX ] -1                                       [ dirY      -dirX ]
    // [               ]       =  1/(planeX*dirY-dirX*planeY) *   [                 ]
    // [ planeY   dirY ]                                          [ -planeY   planeX ]
    
    int16_t invDet = FIXED_SCALE * FIXED_SCALE / 
                    (g_state.player.planeX * get_sin(g_state.player.dir) - 
                     get_cos(g_state.player.dir) * g_state.player.planeY);  // Required for correct matrix multiplication
    
    int16_t transformX = (invDet * (get_sin(g_state.player.dir) * spriteX - get_cos(g_state.player.dir) * spriteY)) / FIXED_SCALE;
    int16_t transformY = (invDet * (-g_state.player.planeY * spriteX + g_state.player.planeX * spriteY)) / FIXED_SCALE; // This is actually the depth inside the screen.
    
    // Calculate x and y position of the sprite on the screen
    int16_t spriteScreenX = ((SCREEN_WIDTH >> 1) * FIXED_SCALE + (transformX << FIXED_SHIFT) / transformY) / FIXED_SCALE;
    
    // Calculate height of the sprite on screen
    uint16_t spriteHeight = abs((SCREEN_HEIGHT << FIXED_SHIFT) / transformY); // Using 'transformY' is the same as the perpendicular distance from player to sprite
    
    // Calculate width of the sprite
    uint16_t spriteWidth = abs((SCREEN_HEIGHT << FIXED_SHIFT) / transformY);
    
    // Calculate the drawing boundaries
    int16_t drawStartY = -spriteHeight / 2 + SCREEN_HEIGHT / 2;
    if (drawStartY < 0) drawStartY = 0;
    int16_t drawEndY = spriteHeight / 2 + SCREEN_HEIGHT / 2;
    if (drawEndY >= SCREEN_HEIGHT) drawEndY = SCREEN_HEIGHT - 1;
    
    int16_t drawStartX = -spriteWidth / 2 + spriteScreenX;
    if (drawStartX < 0) drawStartX = 0;
    int16_t drawEndX = spriteWidth / 2 + spriteScreenX;
    if (drawEndX >= SCREEN_WIDTH) drawEndX = SCREEN_WIDTH - 1;
    
    // Loop through every vertical stripe of the sprite on screen
    for (int16_t stripe = drawStartX; stripe < drawEndX; stripe++) {
      if (transformY > 0 && stripe > 0 && stripe < SCREEN_WIDTH && transformY < zBuffer[stripe / RESOLUTION]) {
        uint8_t texX = (stripe - (-spriteWidth / 2 + spriteScreenX)) * 8 / spriteWidth;
        
        // Get sprite based on type
        const uint8_t* sprite = NULL;
        switch (g_state.sprites[i].type) {
          case 0: sprite = enemySprite; break;  // Enemy
          case 1: sprite = itemSprite; break;   // Item
          case 2: sprite = playerSprite; break; // Weapon pickup
        }
        
        if (sprite != NULL) {
          // Draw the sprite stripe
          for (int16_t y = drawStartY; y < drawEndY; y++) {
            uint8_t d = y - (drawStartY);
            uint8_t texY = d * 8 / spriteHeight;
            
            uint8_t color = pgm_read_byte(&sprite[texY]) & (1 << (7 - texX)) ? 1 : 0;
            if (color) {
              ssd1306_set_pixel(stripe, y, color);
            }
          }
        }
      }
    }
  }
}

void draw_line_v(uint8_t x, uint8_t y0, uint8_t y1, uint8_t color) {
  for (uint8_t y = y0; y <= y1; y++) {
    ssd1306_set_pixel(x, y, color);
  }
}

void draw_sprite(uint8_t x, uint8_t y, const uint8_t* sprite) {
  for (uint8_t py = 0; py < 8; py++) {
    for (uint8_t px = 0; px < 8; px++) {
      if ((pgm_read_byte(&sprite[py]) >> (7 - px)) & 1) {
        if (x + px < SCREEN_WIDTH && y + py < SCREEN_HEIGHT) {
          ssd1306_set_pixel(x + px, y + py, 1);
        }
      }
    }
  }
}

int16_t get_sin(int16_t angle) {
  while (angle < 0) angle += 360;
  while (angle >= 360) angle -= 360;
  return pgm_read_word(&sinTable[angle]);
}

int16_t get_cos(int16_t angle) {
  while (angle < 0) angle += 360;
  while (angle >= 360) angle -= 360;
  return pgm_read_word(&cosTable[angle]);
}

void audio_setup() {
  // Set up timer for background music
  pinMode(PIN_SPEAKER1, OUTPUT);
  pinMode(PIN_SPEAKER2, OUTPUT);
  
  // Initialize timers for PWM audio
  TCCR2A = 0;
  TCCR2B = 0;
  TCNT2 = 0;
  
  // Set compare match register for desired frequency
  OCR2A = 124;  // For 125Hz (16MHz / 256 / 125 = 500Hz, but with toggling it's 250Hz)
  
  // Turn on CTC mode
  TCCR2A |= (1 << WGM21);
  
  // Set CS21 bit for 64 prescaler
  TCCR2B |= (1 << CS22);
  
  // Enable timer compare interrupt
  TIMSK2 |= (1 << OCIE2A);
}

void play_sound(uint8_t pin, uint16_t frequency, uint16_t duration) {
  // Play a simple tone on specified pin
  tone(pin, frequency, duration);
}

// Timer interrupt for background music
ISR(TIMER2_COMPA_vect) {
  // Simple background music implementation
  // In a real implementation, this would play a sequence of notes
  static uint32_t musicCounter = 0;
  musicCounter++;
  
  // Simple oscillation for background music
  if (musicCounter % 100 == 0) {
    // Play a simple background tone
    // This is a simplified implementation
  }
}