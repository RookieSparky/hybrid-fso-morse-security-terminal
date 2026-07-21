// =============================================================
//  HYBRID FSO TERMINAL — VERICI (basit versiyon)
//  Version: MARK 6b — Keypad YOK, sadece Serial/Bluetooth
//  Board  : Arduino Uno
// =============================================================
//
//  KULLANIM
//  - Serial Monitor veya Bluetooth (HC-05) ile metin yaz, Enter
//  - Lazer otomatik Mors koduyla yayar
//  - "BARON" yazınca lazer sürekli açık (bariyer modu)
//  - "BAROFF" yazınca lazer kapanır
//  - NRF üzerinden alarm gelirse buzzer çalar
//
//  PIN ATAMALARI
//  - Lazer: A3,  Buzzer: A1,  DHT11: A2
//  - OLED I2C: SDA=A4 SCL=A5
//  - NRF: CE=A0, CSN=10, SCK=13, MOSI=11, MISO=12 (3.3V)
//  - HC-05: TX→Arduino RX(0), RX→Arduino TX(1), 5V, GND
// =============================================================

#include <U8g2lib.h>
#include <Wire.h>
#include <SPI.h>
#include <RF24.h>
#include <SimpleDHT.h>

U8G2_SSD1306_128X64_NONAME_2_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

// ── NRF24L01 — sadece dinleyici ──────────────────────────────
RF24 radio(A0, 10);
const byte address[6] = "FSO01";

// ── DHT11 ─────────────────────────────────────────────────────
const int DHT_PIN = A2;
SimpleDHT11 dht11(DHT_PIN);
byte temperature = 0;
byte humidity    = 0;
unsigned long lastDHTRead = 0;

const int LASER_PIN  = A3;
const int BUZZER_PIN = A1;
const int dotDuration = 200;

const char* morseLetters[] = {
  ".-","-...","-.-.","-..",".","..-.","--.","....",
  "..",".---","-.-",".-..","--","-.","---",".--.",
  "--.-",".-.","...","-","..-","...-",".--","-..-",
  "-.--","--.."
};

bool          isLaserAlwaysOn = false;
bool          buzzerActive    = false;
String        lastSentMsg     = "";

// =============================================================
void setup() {
  pinMode(LASER_PIN,  OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LASER_PIN,  LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);

  oled.begin();
  oled.setFont(u8g2_font_6x10_tf);
  showSplash();

  if (radio.begin()) {
    radio.openReadingPipe(1, address);
    radio.setPALevel(RF24_PA_LOW);
    radio.startListening();
    Serial.println(F("NRF: dinlemede"));
  } else {
    Serial.println(F("NRF: BAGLANTI YOK"));
  }

  Serial.println(F("=== VERICI HAZIR (MARK 6b - keypad yok) ==="));
  Serial.println(F("Mesaj yaz + Enter -> lazerle gonderilir"));
  Serial.println(F("BARON -> lazer surekli ac (bariyer)"));
  Serial.println(F("BAROFF -> lazer kapat"));
  delay(1500);
  okuDHT();
  updateScreen();
}

// =============================================================
void loop() {
  // DHT11
  if (millis() - lastDHTRead > 3000) {
    okuDHT();
    if (!buzzerActive) updateScreen();
  }

  // NRF ALARM/CLEAR dinle
  if (radio.available()) {
    char mesaj[32] = "";
    radio.read(&mesaj, sizeof(mesaj));

    if (strcmp(mesaj, "ALARM") == 0) {
      Serial.println(F(">>> ALARM"));
      buzzerActive = true;
      digitalWrite(BUZZER_PIN, HIGH);
      showAlarm();
    } else if (strcmp(mesaj, "CLEAR") == 0) {
      Serial.println(F(">>> CLEAR"));
      buzzerActive = false;
      digitalWrite(BUZZER_PIN, LOW);
      updateScreen();
    }
  }

  // Serial / Bluetooth giris
  if (Serial.available() > 0) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    msg.toUpperCase();
    if (msg.length() == 0) return;

    if (msg == "BARON") {
      isLaserAlwaysOn = true;
      digitalWrite(LASER_PIN, HIGH);
      Serial.println(F("Lazer: BARIYER (surekli acik)"));
      updateScreen();
    }
    else if (msg == "BAROFF") {
      isLaserAlwaysOn = false;
      digitalWrite(LASER_PIN, LOW);
      Serial.println(F("Lazer: NORMAL (kapali)"));
      updateScreen();
    }
    else if (msg == "SUSTUR") {
      buzzerActive = false;
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println(F("Buzzer kapatildi"));
      updateScreen();
    }
    else {
      Serial.print(F("Gonderiliyor: "));
      Serial.println(msg);
      lastSentMsg = msg;
      showSending();
      if (isLaserAlwaysOn) { digitalWrite(LASER_PIN, LOW); delay(500); }
      sendString(msg);
      if (isLaserAlwaysOn) { digitalWrite(LASER_PIN, HIGH); }
      Serial.println(F("Gonderildi."));
      updateScreen();
    }

    while (Serial.available() > 0) Serial.read();
  }
}

// =============================================================
void okuDHT() {
  byte t = 0, h = 0;
  int err = dht11.read(&t, &h, NULL);
  if (err == SimpleDHTErrSuccess) {
    temperature = t;
    humidity    = h;
  }
  lastDHTRead = millis();
}

// =============================================================
void showSplash() {
  oled.firstPage();
  do {
    oled.drawStr(20, 20, "FSO TERMINAL");
    oled.drawStr(20, 36, "MARK 6b VERICI");
    oled.drawStr(20, 52, "BT + Serial");
  } while (oled.nextPage());
}

void updateScreen() {
  if (buzzerActive) return;

  char tempBuf[20];
  snprintf(tempBuf, sizeof(tempBuf), "T:%dC  H:%d%%", temperature, humidity);

  oled.firstPage();
  do {
    oled.drawStr(0, 10, "FSO VERICI [BT]");
    oled.drawHLine(0, 13, 128);
    oled.drawStr(0, 26, "Lazer:");
    oled.drawStr(42, 26, isLaserAlwaysOn ? "BARIYER" : "NORMAL");
    oled.drawStr(0, 38, tempBuf);
    oled.drawStr(0, 50, "Son msg:");
    oled.drawStr(48, 50, lastSentMsg.c_str());
    oled.drawStr(0, 62, "Yazip Enter -> gonder");
  } while (oled.nextPage());
}

void showSending() {
  oled.firstPage();
  do {
    oled.drawStr(20, 24, "GONDERILIYOR...");
    oled.drawStr(0, 48, lastSentMsg.c_str());
  } while (oled.nextPage());
}

void showAlarm() {
  oled.firstPage();
  do {
    oled.drawStr(28, 20, "!! IHLAL !!");
    oled.drawStr(0, 36, "Bariyer kesildi!");
    oled.drawStr(0, 50, "Buzzer aktif");
    oled.drawStr(0, 62, "SUSTUR yaz");
  } while (oled.nextPage());
}

void sendString(String message) {
  for (uint8_t i = 0; i < message.length(); i++) {
    char c = message[i];
    if (c >= 'A' && c <= 'Z') {
      transmitMorse(morseLetters[c - 'A']);
      delay(dotDuration * 3);
    } else if (c == ' ') {
      delay(dotDuration * 7);
    }
  }
}

void transmitMorse(const char* code) {
  for (uint8_t i = 0; code[i] != '\0'; i++) {
    digitalWrite(LASER_PIN, HIGH);
    delay(code[i] == '.' ? dotDuration : dotDuration * 3);
    digitalWrite(LASER_PIN, LOW);
    delay(dotDuration);
  }
}
