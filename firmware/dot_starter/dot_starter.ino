#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

#define LCD_SCLK 10
#define LCD_MOSI 11
#define LCD_CS 9
#define LCD_DC 8
#define LCD_RST 14
#define LCD_BL 2
#define I2C_SDA 6
#define I2C_SCL 7
#define TOUCH_INT 5
#define TOUCH_RST 13
#define BAT_ADC 1
#define MOTOR_PIN 15
#define CST816S_ADDR 0x15
#define QMI8658_ADDR 0x6B

Adafruit_GC9A01A display(LCD_CS, LCD_DC, LCD_MOSI, LCD_SCLK, LCD_RST);
int mode = 0;
bool isAwake = true;
unsigned long lastActive = 0;

void buzz(int power, int ms) {
  ledcWrite(MOTOR_PIN, power);
  delay(ms);
  ledcWrite(MOTOR_PIN, 0);
}

uint8_t readTouch() {
  Wire.beginTransmission(CST816S_ADDR);
  Wire.write(0x01);
  if (Wire.endTransmission(false) != 0) return 0;

  Wire.requestFrom((uint8_t)CST816S_ADDR, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0;
}

bool checkLift() {
  Wire.beginTransmission(QMI8658_ADDR);
  Wire.write(0x35);
  if (Wire.endTransmission(false) != 0) return false;

  Wire.requestFrom((uint8_t)QMI8658_ADDR, (uint8_t)6);
  if (Wire.available() < 6) return false;

  int16_t ax = Wire.read() | (Wire.read() << 8);
  int16_t ay = Wire.read() | (Wire.read() << 8);
  int16_t az = Wire.read() | (Wire.read() << 8);

  return (az > 5500 && abs(ay) < 6000);
}

void drawHUD() {
  display.fillScreen(0x0000);
  display.drawCircle(120, 120, 108, 0x07FF);
  display.drawCircle(120, 120, 88, 0x03DF);

  display.setTextColor(0x07FF);
  if (mode == 0) {
    display.setTextSize(3);
    display.setCursor(93, 108);
    display.print("DOT");
  } else {
    float vbat = (analogReadMilliVolts(BAT_ADC) * 2.0f) / 1000.0f;
    int pct = constrain(map((int)(vbat * 100), 330, 420, 0, 100), 0, 100);
    display.setTextSize(2);
    display.setCursor(76, 105);
    display.printf("BAT %d%%", pct);
    display.setTextSize(1);
    display.setCursor(94, 130);
    display.printf("%.2f V", vbat);
  }
}

void setup() {
  Serial.begin(115200);

  ledcAttach(MOTOR_PIN, 20000, 8);
  ledcWrite(MOTOR_PIN, 0);

  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_BL, HIGH);
  display.begin();
  display.setRotation(0);

  Wire.begin(I2C_SDA, I2C_SCL);

  pinMode(TOUCH_RST, OUTPUT);
  digitalWrite(TOUCH_RST, LOW);
  delay(10);
  digitalWrite(TOUCH_RST, HIGH);
  delay(50);
  pinMode(TOUCH_INT, INPUT_PULLUP);

  Wire.beginTransmission(QMI8658_ADDR);
  Wire.write(0x03);
  Wire.write(0x14);
  Wire.endTransmission();

  Wire.beginTransmission(QMI8658_ADDR);
  Wire.write(0x08);
  Wire.write(0x01);
  Wire.endTransmission();

  drawHUD();
  buzz(200, 50);
  lastActive = millis();
}

void loop() {
  uint8_t gesture = readTouch();

  if (gesture != 0) {
    if (!isAwake) {
      isAwake = true;
      digitalWrite(LCD_BL, HIGH);
      drawHUD();
      buzz(180, 40);
    } else if (gesture == 0x05 || gesture == 0x0B) {
      mode = (mode + 1) % 2;
      drawHUD();
      buzz(160, 35);
    }
    lastActive = millis();
    delay(180);
  }

  if (!isAwake && checkLift()) {
    isAwake = true;
    digitalWrite(LCD_BL, HIGH);
    drawHUD();
    buzz(160, 35);
    lastActive = millis();
  }

  if (isAwake && (millis() - lastActive > 15000)) {
    isAwake = false;
    digitalWrite(LCD_BL, LOW);
  }

  delay(30);
}
