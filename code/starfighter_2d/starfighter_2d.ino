#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// Ekran Pinleri (Software SPI - Cizgi/parazit sorununu onlemek icin)
#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8
#define TFT_MOSI 11
#define TFT_SCLK 13

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// Kontrol ve Ses Pinleri
#define JOY_X    A0
#define JOY_Y    A1
#define JOY_SW   2
#define BTN_FIRE 3
#define BTN_RPD  4
#define BTN_SHD  5
#define BTN_RST  6
#define BUZZER   7

// Renk Tanimlari
#define BLACK   0x0000
#define WHITE   0xFFFF
#define RED     0xF800
#define GREEN   0x07E0
#define BLUE    0x001F
#define CYAN    0x07FF
#define YELLOW  0xFFE0
#define ORANGE  0xFD20
#define GRAY    0x4208

// Ekran ve Oyun Sabitleri
const int CENTER_X = 120;
const int CENTER_Y = 120;
const int MAX_RADIUS = 104;

// Oyuncu Degiskenleri
int playerX = 120, playerY = 180;
int prevPlayerX = 120, prevPlayerY = 180;
int lives = 3;
int score = 0;
bool gameOver = false;
bool shieldActive = false;
unsigned long shieldTimer = 0;
unsigned long shieldCooldown = 0;

// Mermi Yapisi
struct Bullet {
  int x, y;
  int prevX, prevY;
  bool active;
};
const int MAX_BULLETS = 8;
Bullet bullets[MAX_BULLETS];
unsigned long lastShotTime = 0;

// Dusman / Asteroid Yapisi
struct Enemy {
  int x, y;
  int prevX, prevY;
  int speed;
  int radius;
  bool active;
};
const int MAX_ENEMIES = 6;
Enemy enemies[MAX_ENEMIES];

// Yildiz Arka Plani
const int NUM_STARS = 18;
int starX[NUM_STARS], starY[NUM_STARS], starSpeed[NUM_STARS];

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(BTN_FIRE, INPUT_PULLUP);
  pinMode(BTN_RPD, INPUT_PULLUP);
  pinMode(BTN_SHD, INPUT_PULLUP);
  pinMode(BTN_RST, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(BLACK);

  randomSeed(analogRead(A5));
  initGame();
}

void initGame() {
  tft.fillScreen(BLACK);
  // Dairesel arena siniri
  tft.drawCircle(CENTER_X, CENTER_Y, 118, BLUE);
  tft.drawCircle(CENTER_X, CENTER_Y, 117, CYAN);

  playerX = 120;
  playerY = 185;
  prevPlayerX = playerX;
  prevPlayerY = playerY;
  lives = 3;
  score = 0;
  gameOver = false;
  shieldActive = false;

  for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
  for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;

  for (int i = 0; i < NUM_STARS; i++) {
    starX[i] = random(30, 210);
    starY[i] = random(30, 210);
    starSpeed[i] = random(1, 3);
  }

  playStartSound();
  drawHUD();
}

void loop() {
  if (gameOver) {
    if (digitalRead(BTN_RST) == LOW || digitalRead(JOY_SW) == LOW) {
      delay(200);
      initGame();
    }
    return;
  }

  if (digitalRead(BTN_RST) == LOW) {
    delay(200);
    initGame();
    return;
  }

  updateStars();
  updatePlayer();
  updateBullets();
  updateEnemies();
  checkCollisions();

  delay(20);
}

void updateStars() {
  for (int i = 0; i < NUM_STARS; i++) {
    if (isInsideCircle(starX[i], starY[i], 114)) {
      tft.drawPixel(starX[i], starY[i], BLACK);
    }
    starY[i] += starSpeed[i];
    if (starY[i] > 230) {
      starY[i] = 10;
      starX[i] = random(25, 215);
    }
    if (isInsideCircle(starX[i], starY[i], 114)) {
      tft.drawPixel(starX[i], starY[i], GRAY);
    }
  }
}

void updatePlayer() {
  int rawX = analogRead(JOY_X);
  int rawY = analogRead(JOY_Y);

  int moveX = 0;
  int moveY = 0;

  if (rawX < 400) moveX = -4;
  else if (rawX > 620) moveX = 4;

  if (rawY < 400) moveY = -4;
  else if (rawY > 620) moveY = 4;

  int nextX = playerX + moveX;
  int nextY = playerY + moveY;

  // Dairesel ekran siniri icinde tut
  if (isInsideCircle(nextX, nextY, MAX_RADIUS)) {
    playerX = nextX;
    playerY = nextY;
  }

  // Kalkan kontrolu (BTN_SHD veya JOY_SW)
  if ((digitalRead(BTN_SHD) == LOW || digitalRead(JOY_SW) == LOW) && !shieldActive && millis() > shieldCooldown) {
    shieldActive = true;
    shieldTimer = millis() + 3000;
    shieldCooldown = millis() + 8000;
    tone(BUZZER, 600, 120);
  }

  if (shieldActive && millis() > shieldTimer) {
    shieldActive = false;
    tft.drawCircle(prevPlayerX, prevPlayerY, 15, BLACK);
  }

  // Ates kontrolu (Tekli: BTN_FIRE, Seri: BTN_RPD)
  unsigned long fireInterval = (digitalRead(BTN_RPD) == LOW) ? 120 : 280;
  if ((digitalRead(BTN_FIRE) == LOW || digitalRead(BTN_RPD) == LOW) && (millis() - lastShotTime > fireInterval)) {
    shootBullet();
    lastShotTime = millis();
  }

  // Titresimsiz gemi cizimi (sadece hareket varsa veya kalkan aktifse eskiyi sil)
  if (playerX != prevPlayerX || playerY != prevPlayerY || shieldActive) {
    drawShip(prevPlayerX, prevPlayerY, BLACK);
    tft.drawCircle(prevPlayerX, prevPlayerY, 15, BLACK);
  }

  drawShip(playerX, playerY, CYAN);
  if (shieldActive) {
    tft.drawCircle(playerX, playerY, 15, GREEN);
  }

  prevPlayerX = playerX;
  prevPlayerY = playerY;
}

void drawShip(int x, int y, uint16_t color) {
  tft.fillTriangle(x, y - 10, x - 8, y + 8, x + 8, y + 8, color);
  if (color != BLACK) {
    tft.fillTriangle(x, y - 4, x - 3, y + 5, x + 3, y + 5, WHITE);
    tft.drawLine(x - 4, y + 9, x - 4, y + 12, ORANGE);
    tft.drawLine(x + 4, y + 9, x + 4, y + 12, ORANGE);
  } else {
    tft.drawLine(x - 4, y + 9, x - 4, y + 12, BLACK);
    tft.drawLine(x + 4, y + 9, x + 4, y + 12, BLACK);
  }
}

void shootBullet() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (!bullets[i].active) {
      bullets[i].x = playerX;
      bullets[i].y = playerY - 12;
      bullets[i].prevX = bullets[i].x;
      bullets[i].prevY = bullets[i].y;
      bullets[i].active = true;
      tone(BUZZER, 1200, 25);
      break;
    }
  }
}

void updateBullets() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      tft.fillRect(bullets[i].prevX - 1, bullets[i].prevY, 3, 6, BLACK);
      bullets[i].y -= 8;

      if (!isInsideCircle(bullets[i].x, bullets[i].y, 112)) {
        bullets[i].active = false;
      } else {
        tft.fillRect(bullets[i].x - 1, bullets[i].y, 3, 6, YELLOW);
        bullets[i].prevX = bullets[i].x;
        bullets[i].prevY = bullets[i].y;
      }
    }
  }
}

void updateEnemies() {
  // Yeni dusman olusturma
  if (random(0, 100) < 8) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (!enemies[i].active) {
        enemies[i].x = random(55, 185);
        enemies[i].y = 25;
        enemies[i].prevX = enemies[i].x;
        enemies[i].prevY = enemies[i].y;
        enemies[i].speed = random(2, 5);
        enemies[i].radius = random(6, 10);
        enemies[i].active = true;
        break;
      }
    }
  }

  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) {
      tft.fillCircle(enemies[i].prevX, enemies[i].prevY, enemies[i].radius, BLACK);
      enemies[i].y += enemies[i].speed;

      if (enemies[i].y > 220 || !isInsideCircle(enemies[i].x, enemies[i].y, 113)) {
        enemies[i].active = false;
      } else {
        tft.fillCircle(enemies[i].x, enemies[i].y, enemies[i].radius, RED);
        tft.drawCircle(enemies[i].x, enemies[i].y, enemies[i].radius - 2, ORANGE);
        enemies[i].prevX = enemies[i].x;
        enemies[i].prevY = enemies[i].y;
      }
    }
  }
}

void checkCollisions() {
  // Mermi - Dusman carpismasi
  for (int b = 0; b < MAX_BULLETS; b++) {
    if (!bullets[b].active) continue;
    for (int e = 0; e < MAX_ENEMIES; e++) {
      if (!enemies[e].active) continue;

      int dx = bullets[b].x - enemies[e].x;
      int dy = bullets[b].y - enemies[e].y;
      int distSq = dx * dx + dy * dy;
      int hitDist = enemies[e].radius + 4;

      if (distSq <= hitDist * hitDist) {
        tft.fillRect(bullets[b].prevX - 1, bullets[b].prevY, 3, 6, BLACK);
        tft.fillCircle(enemies[e].prevX, enemies[e].prevY, enemies[e].radius, BLACK);
        bullets[b].active = false;
        enemies[e].active = false;

        score += 10;
        tone(BUZZER, 400, 40);
        drawHUD();
        break;
      }
    }
  }

  // Oyuncu - Dusman carpismasi
  for (int e = 0; e < MAX_ENEMIES; e++) {
    if (!enemies[e].active) continue;

    int dx = playerX - enemies[e].x;
    int dy = playerY - enemies[e].y;
    int distSq = dx * dx + dy * dy;
    int hitDist = enemies[e].radius + 9;

    if (distSq <= hitDist * hitDist) {
      tft.fillCircle(enemies[e].prevX, enemies[e].prevY, enemies[e].radius, BLACK);
      enemies[e].active = false;

      if (shieldActive) {
        score += 5;
        tone(BUZZER, 800, 40);
        drawHUD();
      } else {
        lives--;
        tone(BUZZER, 150, 200);
        drawHUD();
        if (lives <= 0) {
          triggerGameOver();
          return;
        }
      }
    }
  }
}

void drawHUD() {
  tft.fillRect(72, 12, 96, 18, BLACK);
  tft.setCursor(76, 15);
  tft.setTextColor(WHITE);
  tft.setTextSize(1);
  tft.print("S:");
  tft.print(score);
  tft.print(" L:");
  tft.print(lives);
}

void triggerGameOver() {
  gameOver = true;
  tft.fillScreen(BLACK);
  tft.drawCircle(CENTER_X, CENTER_Y, 118, RED);

  tft.setTextColor(RED);
  tft.setTextSize(2);
  tft.setCursor(66, 90);
  tft.print("GAME OVER");

  tft.setTextColor(WHITE);
  tft.setTextSize(1);
  tft.setCursor(82, 120);
  tft.print("SKOR: ");
  tft.print(score);

  tft.setTextColor(CYAN);
  tft.setCursor(58, 145);
  tft.print("Tekrar: RST / JOY");

  tone(BUZZER, 200, 150);
  delay(160);
  tone(BUZZER, 140, 300);
}

bool isInsideCircle(int x, int y, int r) {
  int dx = x - CENTER_X;
  int dy = y - CENTER_Y;
  return (dx * dx + dy * dy) <= (r * r);
}

void playStartSound() {
  tone(BUZZER, 523, 80);
  delay(90);
  tone(BUZZER, 659, 80);
  delay(90);
  tone(BUZZER, 784, 120);
}
