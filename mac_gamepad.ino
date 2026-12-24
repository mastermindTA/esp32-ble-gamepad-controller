// ESP32 BLE gamepad that works as an Xbox Series X controller.
// Needs: ESP32-BLE-Gamepad v0.8.0 and NimBLE-Arduino.
// Do not touch the sticks while the board is starting (they are calibrated then).
#include <BleGamepad.h>

#if CONFIG_IDF_TARGET_ESP32S3
const int AXIS_PIN[4] = {4, 5, 6, 7};        // left X, left Y, right X, right Y
const int BTN_PIN[4]  = {15, 16, 17, 18};    // A, B, left stick SW, right stick SW
#else   // original ESP32 DevKit
const int AXIS_PIN[4] = {34, 35, 32, 33};
const int BTN_PIN[4]  = {25, 26, 27, 14};
#endif

// Buttons: A, B, Start (left stick click), Select (right stick click)
const uint8_t BTN_ID[4] = {BUTTON_1, BUTTON_2, BUTTON_10, BUTTON_9};

// Change to true if that direction is reversed
const bool INVERT[4] = {false, false, false, false};

const int DEADZONE = 200;   // raise this if a stick drifts

BleGamepad gamepad;
BleGamepadConfiguration config;
int center[4];

int16_t readAxis(int i) {
  int d = analogRead(AXIS_PIN[i]) - center[i];
  if (abs(d) < DEADZONE) return 0;
  int range = (d > 0) ? 4095 - center[i] : center[i];
  long v = (long)(abs(d) - DEADZONE) * 32767 / max(range - DEADZONE, 1);
  if (v > 32767) v = 32767;
  if (d < 0) v = -v;
  return INVERT[i] ? -v : v;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  for (int i = 0; i < 4; i++) pinMode(BTN_PIN[i], INPUT_PULLUP);

  delay(300);
  for (int i = 0; i < 4; i++) {
    long sum = 0;
    for (int n = 0; n < 50; n++) { sum += analogRead(AXIS_PIN[i]); delay(2); }
    center[i] = sum / 50;
  }

  config.setGamepadMode(GamepadMode::XInputSeriesX);
  config.setAutoReport(false);   // send one report per loop
  gamepad.begin(&config);
}

// Keeps each stick inside a circle
int16_t stick(int i) {
  float v = readAxis(i);
  float other = readAxis(i ^ 1);   // the same stick's other axis
  float mag = sqrt(v * v + other * other);
  if (mag > 32767) v = v * 32767 / mag;
  return (int16_t)v;
}

// Print what the board sees, twice a second (Serial Monitor at 115200)
void printStatus() {
  static unsigned long last = 0;
  if (millis() - last < 500) return;
  last = millis();
  Serial.printf("connected=%d buttons=", gamepad.isConnected());
  for (int i = 0; i < 4; i++) Serial.print(digitalRead(BTN_PIN[i]) == LOW ? 1 : 0);
  Serial.print(" sticks=");
  for (int i = 0; i < 4; i++) Serial.printf("%d ", analogRead(AXIS_PIN[i]));
  Serial.println();
}

void loop() {
  printStatus();
  if (gamepad.isConnected()) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(BTN_PIN[i]) == LOW) gamepad.press(BTN_ID[i]);
      else gamepad.release(BTN_ID[i]);
    }
    gamepad.setLeftThumb(stick(0), stick(1));
    gamepad.setRightThumb(stick(2), stick(3));
    gamepad.sendReport();
  }
  delay(10);
}
