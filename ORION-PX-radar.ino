/*
            +------------------+
            |   ARDUINO        |
            |   LEONARDO       |
            |                  |
ICSP MOSI --+---------------- TFT SDA
ICSP SCK  --+---------------- TFT SCL
D7         --+---------------- TFT CS
D6         --+---------------- TFT DC
D5         --+---------------- TFT RST
3.3V       --+---------------- TFT VCC
3.3V       --+---------------- TFT BL
GND        --+---------------- TFT GND

D3         --+---------------- HC-SR04 TRIG
D2         --+--[divisor]----- HC-SR04 ECHO, não foi usado nenuma resistencia no meu caso
5V         --+---------------- HC-SR04 VCC
GND        --+---------------- HC-SR04 GND

*/
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <math.h>

#define TFT_CS   7
#define TFT_DC   6
#define TFT_RST  5

#define TRIG 3
#define ECHO 2

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

int angle = 0;
int lastAngle = 0;

int lastTargetX = -1;
int lastTargetY = -1;

uint16_t darkGreen;
uint16_t radarGreen;
uint16_t glowGreen;

float readDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) return 999;

  return duration * 0.034 / 2;
}

void bootScreen() {

  tft.fillScreen(ST77XX_BLACK);

  uint16_t neonGreen = tft.color565(0, 255, 0);

  // Título principal
  tft.setTextColor(neonGreen);
  tft.setTextSize(3);
  tft.setCursor(30, 60);
  tft.println("ORION-30");

  tft.setTextSize(2);
  tft.setCursor(40, 100);
  tft.println("TACTICAL RADAR");

  delay(800);

  // Firmware
  tft.setTextSize(2);
  tft.setCursor(40, 140);
  tft.print("Firmware v1.0");

  delay(600);

  // Barra de loading
  tft.drawRect(30, 190, 260, 20, neonGreen);

  for (int i = 0; i <= 256; i += 8) {
    tft.fillRect(32, 192, i, 16, neonGreen);
    delay(40);
  }

  delay(500);

  // Status
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(neonGreen);
  tft.setTextSize(2);
  tft.setCursor(60, 120);
  tft.println("SYSTEM ONLINE");

  delay(1000);
}


void drawRadarBase(int cx, int cy, int r) {

  tft.fillScreen(ST77XX_BLACK);

  // círculos escala
  tft.drawCircle(cx, cy, r, radarGreen);          // 30 cm
  tft.drawCircle(cx, cy, r * 2 / 3, darkGreen);  // 20 cm
  tft.drawCircle(cx, cy, r / 3, darkGreen);      // 10 cm

  // cruz
  tft.drawLine(cx - r, cy, cx + r, cy, darkGreen);
  tft.drawLine(cx, cy - r, cx, cy + r, darkGreen);

  // etiquetas
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(1);

  tft.setCursor(cx + r - 20, cy - 10);
  tft.print("30");

  tft.setCursor(cx + (r * 2 / 3) - 15, cy - 10);
  tft.print("20");

  tft.setCursor(cx + (r / 3) - 10, cy - 10);
  tft.print("10");

  tft.setTextSize(2);
  tft.setCursor(10, tft.height() - 25);
  tft.print("MAX 30cm");
}

void setup() {

  pinMode(10, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  tft.init(240, 320);
  tft.setRotation(1);

  darkGreen  = tft.color565(0, 50, 0);
  radarGreen = tft.color565(0, 120, 0);
  glowGreen  = tft.color565(0, 255, 0);

  bootScreen();
  drawRadarBase(tft.width()/2, tft.height()/2, 100);
}

void loop() {

  int cx = tft.width()/2;
  int cy = tft.height()/2;
  int r  = 100;

  // apagar sweep anterior
  float oldRad = lastAngle * PI / 180.0;
  for (int i = 0; i < r; i++) {
    int x = cx + i * cos(oldRad);
    int y = cy + i * sin(oldRad);
    tft.drawPixel(x, y, ST77XX_BLACK);
  }

  // desenhar sweep novo
  float rad = angle * PI / 180.0;
  for (int i = 0; i < r; i++) {
    int x = cx + i * cos(rad);
    int y = cy + i * sin(rad);
    tft.drawPixel(x, y, glowGreen);
  }

  float distance = readDistance();

  // apagar alvo anterior
  if (lastTargetX != -1) {
    tft.fillCircle(lastTargetX, lastTargetY, 4, ST77XX_BLACK);
    lastTargetX = -1;
    lastTargetY = -1;
  }

  // desenhar alvo (0–30 cm)
  if (distance > 1 && distance <= 30) {

    int targetRadius = (distance / 30.0) * r;

    int tx = cx + targetRadius * cos(rad);
    int ty = cy + targetRadius * sin(rad);

    tft.fillCircle(tx, ty, 4, ST77XX_RED);

    lastTargetX = tx;
    lastTargetY = ty;
  }

  // atualizar distância
  tft.fillRect(0, 0, 160, 30, ST77XX_BLACK);
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("RANGE: ");
  if (distance <= 30) {
    tft.print(distance);
    tft.print("cm   ");
  } else {
    tft.print("--   ");
  }

  // ALERT < 5cm
  tft.fillRect(tft.width() - 100, 0, 100, 30, ST77XX_BLACK);
  if (distance > 1 && distance < 5) {
    tft.fillRect(tft.width() - 100, 0, 100, 30, ST77XX_RED);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);
    tft.setCursor(tft.width() - 90, 8);
    tft.print("ALERT");
  }

  lastAngle = angle;

  angle += 4;
  if (angle >= 360) angle = 0;

  delay(20);
}
