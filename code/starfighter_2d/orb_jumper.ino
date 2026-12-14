#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <math.h>

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8
#define TFT_MOSI 11
#define TFT_SCLK 13

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

#define JOY_SW   2
#define BTN_JUMP 3
#define BTN_RST  6
#define BUZZER   7

#define BLACK   0x0000
#define WHITE   0xFFFF
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define YELLOW  0xFFE0

const int CX = 120;
const int CY = 120;
const float BASE_R = 82.0;

float angle = 0.0;
float speed = 0.055;
float jumpHeight = 0.0;
float jumpVel = 0.0;
bool isJumping = false;

int prevPX = 120, prevPY = 120;
float obsAngle = 3.14;
int prevOX = 120, prevOY = 120;

int score = 0;
bool gameOver = false;

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(BTN_JUMP, INPUT_PULLUP);
  pinMode(BTN_RST, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  tft.begin();
  tft.setRotation(0);
  resetOrbGame();
}

void resetOrbGame() {
  tft.fillScreen(BLACK);
  tft.drawCircle(CX, CY, (int)BASE_R + 7, CYAN);
  tft.drawCircle(CX, CY, (int)BASE_R + 8, WHITE);

  angle = 0.0;
  speed = 0.055;
  jumpHeight = 0.0;
  jumpVel = 0.0;
  isJumping = false;
  obsAngle = 3.14;
  score = 0;
  gameOver = false;

  updateOrbScore();
}

void loop() {
  if (gameOver) {
    if (digitalRead(BTN_RST) == LOW || digitalRead(JOY_SW) == LOW || digitalRead(BTN_JUMP) == LOW) {
      delay(250);
      resetOrbGame();
    }
    return;
  }

  if (digitalRead(BTN_RST) == LOW) {
    delay(200);
    resetOrbGame();
    return;
  }

  // Ziplama kontrolu
  if ((digitalRead(BTN_JUMP) == LOW || digitalRead(JOY_SW) == LOW) && !isJumping) {
    isJumping = true;
    jumpVel = 4.6;
    tone(BUZZER, 950, 35);
  }

  if (isJumping) {
    jumpHeight += jumpVel;
    jumpVel -= 0.42;
    if (jumpHeight <= 0) {
      jumpHeight = 0;
      jumpVel = 0;
      isJumping = false;
    }
  }

  // Eski konumlarin temizlenmesi
  tft.fillCircle(prevPX, prevPY, 6, BLACK);
  tft.fillCircle(prevOX, prevOY, 6, BLACK);

  // Aci guncellemesi
  float prevAngle = angle;
  angle += speed;
  if (angle >= 2 * PI) {
    angle -= 2 * PI;
    score++;
    speed += 0.002;
    tone(BUZZER, 1300, 30);
    updateOrbScore();
  }

  float currR = BASE_R - jumpHeight;
  int px = CX + cos(angle) * currR;
  int py = CY + sin(angle) * currR;

  int ox = CX + cos(obsAngle) * BASE_R;
  int oy = CY + sin(obsAngle) * BASE_R;

  // Yeni konumlarin cizimi
  tft.fillCircle(ox, oy, 6, RED);
  tft.fillCircle(px, py, 6, YELLOW);

  prevPX = px;
  prevPY = py;
  prevOX = ox;
  prevOY = oy;

  // Carpisma kontrolu
  int dx = px - ox;
  int dy = py - oy;
  if ((dx * dx + dy * dy) < 100) {
    gameOver = true;
    tone(BUZZER, 180, 250);
    tft.setTextColor(RED);
    tft.setTextSize(2);
    tft.setCursor(66, 105);
    tft.print("GAME OVER");
    tft.setTextColor(WHITE);
    tft.setTextSize(1);
    tft.setCursor(76, 130);
    tft.print("Skor: ");
    tft.print(score);
  }

  delay(18);
}

void updateOrbScore() {
  tft.fillRect(95, 110, 50, 20, BLACK);
  tft.setTextColor(GREEN);
  tft.setTextSize(2);
  tft.setCursor(108, 112);
  tft.print(score);
}
