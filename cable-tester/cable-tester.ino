// =============================================================
// Arduino Cable Continuity Tester
// =============================================================
// Generic N-wire cable tester. Tests continuity of each wire
// and detects shorts between wires.
//
// How it works:
//   - One end of the cable connects to TX pins (output side)
//   - Other end connects to RX pins (input side, with pull-down)
//   - Each TX pin is driven HIGH one at a time
//   - The corresponding RX pin should read HIGH (continuity)
//   - All other RX pins should read LOW (no short)
//
// Hardware:
//   - Button on BUTTON_PIN (pull-up, active LOW)
//   - LED on LED_PIN (steady = pass, blink = fail)
//   - TX pins and RX pins as configured below
// =============================================================

// --------------- Configuration ---------------

// Number of wires in the cable to test (1-5)
const int NUM_WIRES = 3;

// All 5 connector pins are pre-defined.
// Only the first NUM_WIRES pins are used.
//   Wire 1: TX=D2, RX=D7
//   Wire 2: TX=D3, RX=D8
//   Wire 3: TX=D4, RX=D9
//   Wire 4: TX=D5, RX=A0
//   Wire 5: TX=D6, RX=A1
const int TX_PINS[5] = { 2, 3, 4, 5, 6 };
const int RX_PINS[5] = { 7, 8, 9, A0, A1 };

// UI pins
const int BUTTON_PIN = 12;   // Test trigger button (active LOW, internal pull-up)
const int LED_PIN    = 10;   // LED (steady = pass, blink = fail)

// Delay between each wire test (ms) - allows signal to settle
const int TEST_DELAY_MS = 10;

// How long to show result LEDs (ms)
const int RESULT_DISPLAY_MS = 3000;

// --------------- State ---------------

bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY = 50;

// --------------- Setup ---------------

void setup() {
  Serial.begin(9600);
  while (!Serial) { ; }

  // UI pins
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  // TX pins as output, initially LOW
  for (int i = 0; i < NUM_WIRES; i++) {
    pinMode(TX_PINS[i], OUTPUT);
    digitalWrite(TX_PINS[i], LOW);
  }

  // RX pins as input (use external 10k pull-down resistors to GND)
  for (int i = 0; i < NUM_WIRES; i++) {
    pinMode(RX_PINS[i], INPUT);
  }

  // Turn off LED
  digitalWrite(LED_PIN, LOW);

  Serial.println(F("========================================"));
  Serial.println(F("  Arduino Cable Continuity Tester"));
  Serial.print(F("  Configured for "));
  Serial.print(NUM_WIRES);
  Serial.println(F("-wire cable"));
  Serial.println(F("========================================"));
  Serial.println(F("Press button to start test."));
  Serial.println();
}

// --------------- Main Loop ---------------

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  // Debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    // Detect falling edge (button press)
    static bool stableState = HIGH;
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        runTest();
      }
    }
  }

  lastButtonState = reading;
}

// --------------- Test Logic ---------------

void runTest() {
  Serial.println(F("----------------------------------------"));
  Serial.println(F("Starting cable test..."));
  Serial.println();

  // Turn off LED
  digitalWrite(LED_PIN, LOW);

  bool allPass = true;
  int openCount = 0;    // Wires with no continuity
  int shortCount = 0;   // Detected shorts between wires

  for (int tx = 0; tx < NUM_WIRES; tx++) {
    // Drive one TX pin HIGH
    digitalWrite(TX_PINS[tx], HIGH);
    delay(TEST_DELAY_MS);

    // Check all RX pins
    for (int rx = 0; rx < NUM_WIRES; rx++) {
      bool rxState = digitalRead(RX_PINS[rx]);

      if (tx == rx) {
        // This is the corresponding wire - should be HIGH (continuity)
        if (rxState == HIGH) {
          Serial.print(F("  Wire "));
          Serial.print(tx + 1);
          Serial.println(F(": OK (continuity)"));
        } else {
          Serial.print(F("  Wire "));
          Serial.print(tx + 1);
          Serial.println(F(": FAIL (open / no continuity)"));
          allPass = false;
          openCount++;
        }
      } else {
        // This is a different wire - should be LOW (no short)
        if (rxState == HIGH) {
          Serial.print(F("  SHORT detected: wire "));
          Serial.print(tx + 1);
          Serial.print(F(" <-> wire "));
          Serial.println(rx + 1);
          allPass = false;
          shortCount++;
        }
      }
    }

    // Reset TX pin
    digitalWrite(TX_PINS[tx], LOW);
    delay(TEST_DELAY_MS);
  }

  // Print summary
  Serial.println();
  if (allPass) {
    Serial.println(F("  >>> PASS: All wires OK, no shorts <<<"));
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.print(F("  >>> FAIL: "));
    if (openCount > 0) {
      Serial.print(openCount);
      Serial.print(F(" open"));
    }
    if (openCount > 0 && shortCount > 0) {
      Serial.print(F(", "));
    }
    if (shortCount > 0) {
      Serial.print(shortCount);
      Serial.print(F(" short(s)"));
    }
    Serial.println(F(" <<<"));
    // Blink LED to indicate failure
    for (int i = 0; i < 6; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(250);
      digitalWrite(LED_PIN, LOW);
      delay(250);
    }
  }

  Serial.println(F("----------------------------------------"));
  Serial.println();

  if (allPass) {
    // Show steady LED for a while, then turn off
    delay(RESULT_DISPLAY_MS);
    digitalWrite(LED_PIN, LOW);
  }
}
