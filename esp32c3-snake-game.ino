// Full ESP32-C3 Snake Game using SSD1306 OLED + 1 Capacitive Touch Button
// Controls:
// - Short touch  : Turn RIGHT
// - Long touch   : Turn LEFT
// - Game Over    : Touch to restart

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

#define TOUCH_PIN 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---------------- GAME GRID ----------------
#define CELL_SIZE 4
#define GRID_W (SCREEN_WIDTH / CELL_SIZE)   // 32
#define GRID_H (SCREEN_HEIGHT / CELL_SIZE)  // 16

struct Point {
  int x;
  int y;
};

Point snake[GRID_W * GRID_H];
int snakeLength;

Point food;

enum Dir { UP, RIGHT, DOWN, LEFT };
Dir direction;

unsigned long lastMove = 0;
unsigned long moveDelay = 140;

bool gameOver = false;
int score = 0;
int highScore = 0;

// ---------------- TOUCH ----------------
bool lastTouch = false;
unsigned long touchStart = 0;
const unsigned long LONG_PRESS = 350;

// --------------------------------------------------

void spawnFood() {
  bool valid;
  do {
    valid = true;
    food.x = random(GRID_W);
    food.y = random(GRID_H);
    for (int i = 0; i < snakeLength; i++) {
      if (snake[i].x == food.x && snake[i].y == food.y) {
        valid = false;
        break;
      }
    }
  } while (!valid);
}

// --------------------------------------------------

void resetGame() {
  score = 0;
  snakeLength = 5;
  direction = RIGHT;
  for (int i = 0; i < snakeLength; i++) {
    snake[i] = {GRID_W / 2 - i, GRID_H / 2};
  }
  spawnFood();
  gameOver = false;
}

// --------------------------------------------------

void handleTouch() {
  bool touch = digitalRead(TOUCH_PIN);

  if (touch && !lastTouch) {
    touchStart = millis();
  }

  if (!touch && lastTouch) {
    unsigned long duration = millis() - touchStart;
    if (duration > LONG_PRESS) {
      direction = (Dir)((direction + 3) % 4);  // LEFT turn
    } else {
      direction = (Dir)((direction + 1) % 4);  // RIGHT turn
    }
  }

  lastTouch = touch;
}

// --------------------------------------------------

void moveSnake() {
  Point head = snake[0];

  switch (direction) {
    case UP:    head.y--; break;
    case DOWN:  head.y++; break;
    case LEFT:  head.x--; break;
    case RIGHT: head.x++; break;
  }

  // Wall collision
  if (head.x < 0 || head.x >= GRID_W || head.y < 0 || head.y >= GRID_H) {
    gameOver = true;
    return;
  }

  // Self collision
  for (int i = 0; i < snakeLength; i++) {
    if (snake[i].x == head.x && snake[i].y == head.y) {
      gameOver = true;
      return;
    }
  }

  // Move body
  for (int i = snakeLength - 1; i > 0; i--) {
    snake[i] = snake[i - 1];
  }

  snake[0] = head;

  // Food
  if (head.x == food.x && head.y == food.y) {
    score += 10;
    if (score > highScore) highScore = score;
    snakeLength++;
    spawnFood();
    if (moveDelay > 60) moveDelay -= 3;
  }
}

// --------------------------------------------------

void drawGame() {
  display.clearDisplay();

  // Snake
  for (int i = 0; i < snakeLength; i++) {
    display.fillRect(
      snake[i].x * CELL_SIZE,
      snake[i].y * CELL_SIZE,
      CELL_SIZE,
      CELL_SIZE,
      SSD1306_WHITE
    );
  }

  // Food
  display.fillRect(
    food.x * CELL_SIZE,
    food.y * CELL_SIZE,
    CELL_SIZE,
    CELL_SIZE,
    SSD1306_WHITE
  );

  display.display();
}

// --------------------------------------------------

void drawGameOver() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(32, 10);
  display.println("GAME OVER");

  display.setCursor(20, 26);
  display.print("Score: ");
  display.println(score);

  display.setCursor(20, 38);
  display.print("Highest: ");
  display.println(highScore);

  display.setCursor(12, 52);
  display.println("Touch to restart");

  display.display();
}

// --------------------------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);

  Wire.begin(6, 7); // SDA, SCL for ESP32-C3

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED init failed");
    while (1);
  }

  randomSeed(analogRead(0));

  resetGame();
}

// --------------------------------------------------

void loop() {
  handleTouch();

  if (gameOver) {
    drawGameOver();
    if (digitalRead(TOUCH_PIN)) {
      delay(300);
      resetGame();
    }
    return;
  }

  if (millis() - lastMove > moveDelay) {
    lastMove = millis();
    moveSnake();
    drawGame();
  }
}
