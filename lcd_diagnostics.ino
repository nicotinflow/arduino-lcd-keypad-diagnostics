#include <LiquidCrystal.h>

// Standard 16x2 LCD Keypad Shield pin mapping
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

const int PIN_KEYPAD = A0;
const int PIN_BACKLIGHT = 10;

enum Button {
  BTN_NONE,
  BTN_RIGHT,
  BTN_UP,
  BTN_DOWN,
  BTN_LEFT,
  BTN_SELECT
};

uint8_t selectedChannel = 1; // Monitors A1..A5
unsigned long lastUpdate = 0;

Button readKeypad() {
  int adc = analogRead(PIN_KEYPAD);
  if (adc > 1000) return BTN_NONE;
  if (adc < 50)   return BTN_RIGHT;
  if (adc < 250)  return BTN_UP;
  if (adc < 450)  return BTN_DOWN;
  if (adc < 650)  return BTN_LEFT;
  if (adc < 850)  return BTN_SELECT;
  return BTN_NONE;
}

const char* buttonName(Button btn) {
  switch (btn) {
    case BTN_RIGHT:  return "RIGHT ";
    case BTN_UP:     return "UP    ";
    case BTN_DOWN:   return "DOWN  ";
    case BTN_LEFT:   return "LEFT  ";
    case BTN_SELECT: return "SELECT";
    default:         return "IDLE  ";
  }
}

void setup() {
  pinMode(PIN_BACKLIGHT, OUTPUT);
  digitalWrite(PIN_BACKLIGHT, HIGH);

  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.print("LCD Diag v1.0");
  delay(800);
  lcd.clear();
}

void loop() {
  Button btn = readKeypad();
  if (btn == BTN_UP && selectedChannel < 5) {
    selectedChannel++;
    delay(180);
  } else if (btn == BTN_DOWN && selectedChannel > 1) {
    selectedChannel--;
    delay(180);
  }

  if (millis() - lastUpdate >= 200) {
    lastUpdate = millis();

    int rawVal = analogRead(A0 + selectedChannel);
    float voltage = (rawVal * 5.0f) / 1023.0f;

    lcd.setCursor(0, 0);
    lcd.print("CH:A");
    lcd.print(selectedChannel);
    lcd.print(" ");
    lcd.print(voltage, 2);
    lcd.print("V   ");

    lcd.setCursor(0, 1);
    lcd.print("RAW:");
    lcd.print(rawVal);
    lcd.print("   ");
    lcd.setCursor(10, 1);
    lcd.print(buttonName(btn));

    Serial.print("A");
    Serial.print(selectedChannel);
    Serial.print(": ");
    Serial.print(rawVal);
    Serial.print(" (");
    Serial.print(voltage, 3);
    Serial.println(" V)");
  }
}
