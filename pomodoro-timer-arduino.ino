#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int startButton = 2;
const int modeButton = 3;
const int ledPin = 8;
const int buzzerPin = 9;

struct Preset {
  int workMin;
  int breakMin;
};

Preset presets[] = {
  {25, 5},
  {50, 10},
  {90, 20}
};

int currentPreset = 0;

bool timerRunning = false;
bool breakMode = false;

unsigned long startTime;
unsigned long timerLength;

void showPreset() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Mode: ");

  lcd.print(presets[currentPreset].workMin);
  lcd.print("/");
  lcd.print(presets[currentPreset].breakMin);

  lcd.setCursor(0, 1);
  lcd.print("Press Start");
}

void setup() {

  pinMode(startButton, INPUT_PULLUP);
  pinMode(modeButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  showPreset();
}

void loop() {

  // CHANGE PRESET
  if (digitalRead(modeButton) == LOW && !timerRunning) {

    currentPreset++;

    if (currentPreset >= 3) {
      currentPreset = 0;
    }

    showPreset();

    delay(300);
  }

  // START TIMER
  if (digitalRead(startButton) == LOW && !timerRunning) {

    timerRunning = true;
    breakMode = false;

    timerLength =
      presets[currentPreset].workMin * 60UL * 1000UL;

    startTime = millis();

    digitalWrite(ledPin, HIGH);

    lcd.clear();

    delay(300);
  }

  // TIMER RUNNING
  if (timerRunning) {

    unsigned long elapsed = millis() - startTime;
    unsigned long remaining = timerLength - elapsed;

    int minutes = remaining / 60000;
    int seconds = (remaining % 60000) / 1000;

    lcd.setCursor(0, 0);

    if (!breakMode) {
      lcd.print("Focus Time   ");
    } else {
      lcd.print("Break Time   ");
    }

    lcd.setCursor(0, 1);

    if (minutes < 10) lcd.print("0");
    lcd.print(minutes);

    lcd.print(":");

    if (seconds < 10) lcd.print("0");
    lcd.print(seconds);

    if (elapsed >= timerLength) {

      tone(buzzerPin, 1000, 1000);

      if (!breakMode) {

        breakMode = true;

        timerLength =
          presets[currentPreset].breakMin *
          60UL * 1000UL;

        startTime = millis();

        digitalWrite(ledPin, LOW);

      } else {

        timerRunning = false;

        lcd.clear();
        lcd.print("Session Done");

        delay(3000);

        showPreset();
      }
    }
  }

  delay(200);
}