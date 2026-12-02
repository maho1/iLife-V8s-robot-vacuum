#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/gpio.h"

// ================== PODEŠAVANJE IR PIN-A ==================
const uint8_t kIrLed = 10; // GPIO 10 (baza tranzistora -> IR + Zelena LED)

// ================== GOTOVI RAW NIZOVI (19 impulsa, 38kHz) ==================
const uint16_t RAW_NAPRED      [19] = {4550, 4400, 600, 550, 600, 550, 600, 1650, 600, 1650, 600, 550, 600, 1650, 600, 1650, 600, 550, 600}; // 54
const uint16_t RAW_LEVO        [19] = {4550, 4400, 600, 550, 600, 1650, 600, 1650, 600, 1650, 600, 550, 600, 1650, 600, 1650, 600, 550, 600}; // 118
const uint16_t RAW_DESNO       [19] = {4550, 4400, 600, 1650, 600, 550, 600, 550, 600, 550, 600, 1650, 600, 1650, 600, 550, 600, 550, 600}; // 140
const uint16_t RAW_START_PAUZA [19] = {4550, 4400, 600, 550, 600, 1650, 600, 550, 600, 1650, 600, 550, 600, 1650, 600, 550, 600, 550, 600}; // 84
const uint16_t RAW_HOME        [19] = {4550, 4400, 600, 550, 600, 550, 600, 550, 600, 1650, 600, 550, 600, 550, 600, 1650, 600, 550, 600}; // 18
const uint16_t RAW_MIN_MAX     [19] = {4550, 4400, 600, 1650, 600, 550, 600, 550, 600, 1650, 600, 1650, 600, 550, 600, 550, 600, 550, 600}; // 152 (MIN / MAX brzina usisa i kapljanja)
const uint16_t RAW_SPOT        [19] = {4550, 4400, 600, 1650, 600, 550, 600, 1650, 600, 1650, 600, 1650, 600, 1650, 600, 1650, 600, 550, 600}; // 190
const uint16_t RAW_IVICE       [19] = {4550, 4400, 600, 1650, 600, 1650, 600, 550, 600, 1650, 600, 1650, 600, 1650, 600, 550, 600, 550, 600}; // 220

struct Button {
  uint8_t pin;
  const uint16_t* rawCode;
  const char* name;
  bool holdable;
  bool lastState;
};

Button buttons[8] = {
  {0, RAW_NAPRED,      "Napred",        true,  HIGH},
  {1, RAW_LEVO,        "Levo",          true,  HIGH},
  {2, RAW_DESNO,       "Desno",         true,  HIGH},
  {3, RAW_START_PAUZA, "Start / Pauza", false, HIGH}, // SAMO OVAJ TASTER BUDI UREĐAJ
  {4, RAW_HOME,        "Home / Baza",   false, HIGH},
  {5, RAW_MIN_MAX,     "MIN / MAX",     false, HIGH},
  {6, RAW_SPOT,        "Spot",          false, HIGH},
  {7, RAW_IVICE,       "Ivice",         false, HIGH}
};

unsigned long lastActivityTime = 0;
const unsigned long SLEEP_TIMEOUT = 10000; // 10 sekundi do spavanja

// ================== SLANJE RAW NIZA NA 38kHz (HARDVERSKI PWM) ==================
void sendRawSignal(const uint16_t* rawArray, int repeats) {
  for (int r = 0; r < repeats; r++) {
    for (int i = 0; i < 19; i++) {
      if (i % 2 == 0) {
        ledcWrite(kIrLed, 128);
      } else {
        ledcWrite(kIrLed, 0);
      }
      delayMicroseconds(rawArray[i]);
    }
    ledcWrite(kIrLed, 0);
    if (repeats > 1) delay(40);
  }
}

// ================== ULAZAK U SLEEP (SAMO GPIO 3 BUDI) ==================
void goToSleep() {
  Serial.println("Ulazim u Sleep (samo GPIO 3 budi)...");
  Serial.flush();
  ledcWrite(kIrLed, 0);

  gpio_wakeup_enable(GPIO_NUM_3, GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_light_sleep_start();

  // Nakon buđenja pritiskom na GPIO 3:
  lastActivityTime = millis();
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);

  ledcAttach(kIrLed, 38000, 8);
  ledcWrite(kIrLed, 0);

  // Kratak test blic pri uključivanju (treba da trepne zelena LED!)
  ledcWrite(kIrLed, 128);
  delay(200);
  ledcWrite(kIrLed, 0);

  for (int i = 0; i < 8; i++) {
    pinMode(buttons[i].pin, INPUT_PULLUP);
  }

  lastActivityTime = millis();
}

// ================== LOOP ==================
void loop() {
  bool anyPressed = false;

  for (int i = 0; i < 8; i++) {
    bool currentState = digitalRead(buttons[i].pin);

    if (currentState == LOW) {
      anyPressed = true;
      lastActivityTime = millis();

      if (buttons[i].holdable) {
        sendRawSignal(buttons[i].rawCode, 1);
        delay(120);
      } else if (buttons[i].lastState == HIGH) {
        delay(25);
        if (digitalRead(buttons[i].pin) == LOW) {
          Serial.println("Poslato: " + String(buttons[i].name));
          sendRawSignal(buttons[i].rawCode, 2);
        }
      }
    }

    buttons[i].lastState = currentState;
  }

  if (!anyPressed && (millis() - lastActivityTime >= SLEEP_TIMEOUT)) {
    goToSleep();
  }

  delay(10);
}
