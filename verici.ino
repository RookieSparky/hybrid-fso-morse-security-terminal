// =============================================================
//  HYBRID FSO TERMINAL — VERICI (Transmitter) Station
//  Author : RookieSparky
//  Version: MARK 2 (Buzzer updated)
//  Board  : Arduino Uno / Nano
// =============================================================
//
//  PIN BAĞLANTILARI / WIRING
//  ─────────────────────────
//  Laser (+)  →  Pin 9
//  Laser (-)  →  GND
//  Button     →  Pin 7  +  GND   (INPUT_PULLUP, no resistor needed)
//
//  KULLANIM / USAGE
//  ─────────────────────────
//  1. Butona bas → Lazer bariyerini aç/kapat
//  2. Seri port'a metin yaz → Mors kodu ile gönder (9600 baud)
// =============================================================

int laserPin  = 9;
int btnPin    = 7;
int unitDelay = 200;   // Morse speed (ms) – increase to slow down

bool barrierMode = false;

void setup() {
  pinMode(laserPin, OUTPUT);
  pinMode(btnPin,   INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("=== VERICI HAZIR / TRANSMITTER READY ===");
  Serial.println("1. Press button to toggle laser barrier.");
  Serial.println("2. Type a message in Serial Monitor and press Enter.");
}

void loop() {
  // ── 1. BUTTON: toggle barrier mode ──────────────────────────
  if (digitalRead(btnPin) == LOW) {
    delay(250);
    barrierMode = !barrierMode;
    if (barrierMode) {
      digitalWrite(laserPin, HIGH);
      Serial.println("\n>>> Laser Barrier: ON");
    } else {
      digitalWrite(laserPin, LOW);
      Serial.println("\n>>> Laser Barrier: OFF");
    }
    while (digitalRead(btnPin) == LOW);
  }

  // ── 2. SERIAL INPUT: transmit message via Morse ─────────────
  if (Serial.available() > 0) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    msg.toUpperCase();

    if (msg.length() > 0) {
      Serial.println("\nSending: " + msg);

      // If barrier is active, briefly turn off so receiver doesn't
      // mistake the start of transmission for an intrusion event.
      if (barrierMode) {
        digitalWrite(laserPin, LOW);
        delay(unitDelay * 5);
      }

      for (int i = 0; i < (int)msg.length(); i++) {
        sendMorse(msg[i]);
      }

      if (barrierMode) {
        digitalWrite(laserPin, HIGH);
        Serial.println("Transmission complete. Barrier back ON.");
      } else {
        digitalWrite(laserPin, LOW);
        Serial.println("Transmission complete. Laser OFF.");
      }

      // Flush leftover bytes to prevent repeated transmissions
      while (Serial.available() > 0) Serial.read();
    }
  }
}

// ── MORSE HELPERS ────────────────────────────────────────────
void dot()  { digitalWrite(laserPin, HIGH); delay(unitDelay);     digitalWrite(laserPin, LOW); delay(unitDelay); }
void dash() { digitalWrite(laserPin, HIGH); delay(unitDelay * 3); digitalWrite(laserPin, LOW); delay(unitDelay); }

void sendMorse(char l) {
  switch (l) {
    case 'A': dot(); dash(); break;
    case 'B': dash(); dot(); dot(); dot(); break;
    case 'C': dash(); dot(); dash(); dot(); break;
    case 'D': dash(); dot(); dot(); break;
    case 'E': dot(); break;
    case 'F': dot(); dot(); dash(); dot(); break;
    case 'G': dash(); dash(); dot(); break;
    case 'H': dot(); dot(); dot(); dot(); break;
    case 'I': dot(); dot(); break;
    case 'J': dot(); dash(); dash(); dash(); break;
    case 'K': dash(); dot(); dash(); break;
    case 'L': dot(); dash(); dot(); dot(); break;
    case 'M': dash(); dash(); break;
    case 'N': dash(); dot(); break;
    case 'O': dash(); dash(); dash(); break;
    case 'P': dot(); dash(); dash(); dot(); break;
    case 'Q': dash(); dash(); dot(); dash(); break;
    case 'R': dot(); dash(); dot(); break;
    case 'S': dot(); dot(); dot(); break;
    case 'T': dash(); break;
    case 'U': dot(); dot(); dash(); break;
    case 'V': dot(); dot(); dot(); dash(); break;
    case 'W': dot(); dash(); dash(); break;
    case 'X': dash(); dot(); dot(); dash(); break;
    case 'Y': dash(); dot(); dash(); dash(); break;
    case 'Z': dash(); dash(); dot(); dot(); break;
    case ' ': delay(unitDelay * 4); break;
    // digits
    case '0': dash(); dash(); dash(); dash(); dash(); break;
    case '1': dot(); dash(); dash(); dash(); dash(); break;
    case '2': dot(); dot(); dash(); dash(); dash(); break;
    case '3': dot(); dot(); dot(); dash(); dash(); break;
    case '4': dot(); dot(); dot(); dot(); dash(); break;
    case '5': dot(); dot(); dot(); dot(); dot(); break;
    case '6': dash(); dot(); dot(); dot(); dot(); break;
    case '7': dash(); dash(); dot(); dot(); dot(); break;
    case '8': dash(); dash(); dash(); dot(); dot(); break;
    case '9': dash(); dash(); dash(); dash(); dot(); break;
  }
  delay(unitDelay * 2); // inter-character gap
}
