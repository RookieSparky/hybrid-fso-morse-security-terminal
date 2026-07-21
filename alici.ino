// =============================================================
//  HYBRID FSO TERMINAL — ALICI (Receiver) Station
//  Author : RookieSparky
//  Version: MARK 2 (Buzzer updated)
//  Board  : Arduino Uno / Nano
// =============================================================
//
//  PIN BAĞLANTILARI / WIRING
//  ─────────────────────────
//  LDR leg 1   →  5V
//  LDR leg 2   →  A0  +  10kΩ resistor to GND  (voltage divider)
//  Button      →  Pin 5  +  GND  (INPUT_PULLUP, no resistor needed)
//  Buzzer (+)  →  Pin 8
//  Buzzer (-)  →  GND
//
//  CALIBRATION VALUES (room-specific, re-measure if environment changes)
//  ──────────────────────────────────────────────────────────────────────
//  Laser ON  (direct hit) : ~1016
//  Ambient   (laser off)  : ~740
//  Threshold              :  850   ← midpoint, acts as hysteresis filter
//
//  KULLANIM / USAGE
//  ─────────────────────────
//  Default mode : Morse communication decoder (prints to Serial Monitor)
//  Button press : Toggle security (tripwire) mode – buzzer sounds on breach
// =============================================================

const int LDR_PIN     = A0;
const int BTN_PIN     = 5;
const int BUZZER_PIN  = 8;
const int THRESHOLD   = 850;  // adjust if LDR readings differ in your environment

bool isArmed         = false;
bool alarmTriggered  = false;

// ── Morse timing state ───────────────────────────────────────
unsigned long stateChangeTime = 0;
bool          lastLaserState  = true;
String        morseBuffer     = "";

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BTN_PIN,    INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("=== FSO INTELLIGENCE TERMINAL ACTIVE ===");
  Serial.println(">>> Mode: COMMUNICATION (Security OFF)");
  Serial.println("Press button to arm/disarm security mode.");
}

void loop() {
  int  ldrValue   = analogRead(LDR_PIN);
  bool isLaserOn  = (ldrValue > THRESHOLD);

  // ── 1. BUTTON: toggle armed / communication mode ──────────
  if (digitalRead(BTN_PIN) == LOW) {
    delay(250);
    isArmed = !isArmed;
    alarmTriggered = false;

    if (isArmed) {
      Serial.println("\n===========================================");
      Serial.println(">>> SECURITY ARMED  (Barrier Active)");
      Serial.println("===========================================");
      tone(BUZZER_PIN, 1200, 200);
    } else {
      Serial.println("\n===========================================");
      Serial.println(">>> COMMUNICATION MODE  (Awaiting message...)");
      Serial.println("===========================================");
      noTone(BUZZER_PIN);
      tone(BUZZER_PIN, 600, 200);
      stateChangeTime = millis();
      lastLaserState  = isLaserOn;
      morseBuffer     = "";
    }
    while (digitalRead(BTN_PIN) == LOW);
  }

  // ── 2. SECURITY MODE: tripwire logic ──────────────────────
  if (isArmed) {
    if (!isLaserOn) {
      if (!alarmTriggered) {
        Serial.println("\n!!! BREACH DETECTED: MOTION SENSED !!!");
        alarmTriggered = true;
      }
      tone(BUZZER_PIN, 900); delay(100);
      tone(BUZZER_PIN, 600); delay(100);
    } else {
      if (alarmTriggered) {
        Serial.println("--- SECURITY: Laser line restored. Alarm silenced. ---");
        alarmTriggered = false;
      }
      noTone(BUZZER_PIN);
    }

  // ── 3. COMMUNICATION MODE: real-time Morse decoder ────────
  } else {
    if (isLaserOn != lastLaserState) {
      unsigned long duration = millis() - stateChangeTime;
      stateChangeTime = millis();
      lastLaserState  = isLaserOn;

      if (!isLaserOn) {
        // Laser just turned OFF → measure how long it was ON (pulse width)
        if      (duration >  50 && duration <= 400) { morseBuffer += "."; Serial.print("."); }
        else if (duration > 400 && duration <  1000) { morseBuffer += "-"; Serial.print("-"); }

      } else {
        // Laser just turned ON → measure how long it was OFF (gap width)
        if (duration > 300 && duration <= 900) {
          // Inter-character gap → decode current buffer
          if (morseBuffer.length() > 0) {
            char c = decodeMorse(morseBuffer);
            Serial.print(" => [ "); Serial.print(c); Serial.println(" ]");
            morseBuffer = "";
          }
        } else if (duration > 900) {
          // Word gap
          if (morseBuffer.length() > 0) {
            char c = decodeMorse(morseBuffer);
            Serial.print(" => [ "); Serial.print(c); Serial.println(" ]");
            morseBuffer = "";
          }
          Serial.println(" (Word Space)");
        }
      }
    }

    // End-of-message timeout: laser idle for >1 s with pending buffer
    if (isLaserOn && morseBuffer.length() > 0 && (millis() - stateChangeTime > 1000)) {
      char c = decodeMorse(morseBuffer);
      Serial.print(" => [ "); Serial.print(c); Serial.println(" ]\n--- Message Complete ---\n");
      morseBuffer = "";
    }
  }
}

// ── MORSE DICTIONARY ─────────────────────────────────────────
char decodeMorse(String m) {
  // Letters
  if (m == ".-")   return 'A'; if (m == "-...")  return 'B';
  if (m == "-.-.")  return 'C'; if (m == "-..")   return 'D';
  if (m == ".")     return 'E'; if (m == "..-.")  return 'F';
  if (m == "--.")   return 'G'; if (m == "....")  return 'H';
  if (m == "..")    return 'I'; if (m == ".---")  return 'J';
  if (m == "-.-")   return 'K'; if (m == ".-..")  return 'L';
  if (m == "--")    return 'M'; if (m == "-.")    return 'N';
  if (m == "---")   return 'O'; if (m == ".--.")  return 'P';
  if (m == "--.-")  return 'Q'; if (m == ".-.")   return 'R';
  if (m == "...")   return 'S'; if (m == "-")     return 'T';
  if (m == "..-")   return 'U'; if (m == "...-")  return 'V';
  if (m == ".--")   return 'W'; if (m == "-..-")  return 'X';
  if (m == "-.--")  return 'Y'; if (m == "--..")  return 'Z';
  // Digits
  if (m == "-----") return '0'; if (m == ".----") return '1';
  if (m == "..---") return '2'; if (m == "...--") return '3';
  if (m == "....-") return '4'; if (m == ".....") return '5';
  if (m == "-....") return '6'; if (m == "--...") return '7';
  if (m == "---..") return '8'; if (m == "----.") return '9';
  return '?';
}
