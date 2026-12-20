// Define keypad matrix dimensions
const byte ROWS = 4;
const byte COLS = 4;

// Keypad mapping matrix
const char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Keypad Pins: 2-5 (Rows), 6-9 (Columns)
const byte rowPins[ROWS] = {2, 3, 4, 5};
const byte colPins[COLS] = {6, 7, 8, 9};

// LED Pins: 10 to 13
const byte ledPins[4] = {10, 11, 12, 13};

void setup() {
  // Initialize LED pins as outputs
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  // Initialize row pins as inputs with internal pull-up resistors
  for (int i = 0; i < ROWS; i++) {
    pinMode(rowPins[i], INPUT_PULLUP);
  }

  // Initialize column pins as outputs set to HIGH
  for (int j = 0; j < COLS; j++) {
    pinMode(colPins[j], OUTPUT);
    digitalWrite(colPins[j], HIGH);
  }
}

void loop() {
  char key = getKeypress();

  if (key != '\0') {
    switch (key) {
      // 15 Unique Patterns (Each lasts 1 second total)
      case '1': triggerPattern(HIGH, LOW,  LOW,  LOW,  1000); break;
      case '2': triggerPattern(LOW,  HIGH, LOW,  LOW,  1000); break;
      case '3': triggerPattern(LOW,  LOW,  HIGH, LOW,  1000); break;
      case 'A': triggerPattern(LOW,  LOW,  LOW,  HIGH, 1000); break;
      
      case '4': triggerPattern(HIGH, HIGH, LOW,  LOW,  1000); break;
      case '5': triggerPattern(LOW,  HIGH, HIGH, LOW,  1000); break;
      case '6': triggerPattern(LOW,  LOW,  HIGH, HIGH, 1000); break;
      case 'B': triggerPattern(HIGH, LOW,  LOW,  HIGH, 1000); break;
      
      case '7': triggerPattern(HIGH, LOW,  HIGH, LOW,  1000); break;
      case '8': triggerPattern(LOW,  HIGH, LOW,  HIGH, 1000); break;
      case '9': triggerPattern(HIGH, HIGH, HIGH, LOW,  1000); break;
      case 'C': triggerPattern(LOW,  HIGH, HIGH, HIGH, 1000); break;
      
      case '*': triggerPattern(HIGH, LOW,  HIGH, HIGH, 1000); break;
      case '0': triggerPattern(HIGH, HIGH, LOW,  HIGH, 1000); break;
      case '#': triggerPattern(HIGH, HIGH, HIGH, HIGH, 1000); break;

      // 16th Pattern: Sequential chase (250ms per LED)
      case 'D': runChasePattern(); break;
    }
  }
}

// Custom Keypad Scanning Logic (No external libraries required)
char getKeypress() {
  for (int c = 0; c < COLS; c++) {
    digitalWrite(colPins[c], LOW); // Drive column LOW
    
    for (int r = 0; r < ROWS; r++) {
      if (digitalRead(rowPins[r]) == LOW) {
        delay(20); // Basic mechanical key debounce
        while (digitalRead(rowPins[r]) == LOW); // Wait until button is released
        digitalWrite(colPins[c], HIGH);
        return keys[r][c];
      }
    }
    digitalWrite(colPins[c], HIGH); // Restore column HIGH
  }
  return '\0'; // Return null char if no key is pressed
}

// Sets specified LED state, holds for duration, and turns off
void triggerPattern(byte state1, byte state2, byte state3, byte state4, int duration) {
  digitalWrite(ledPins[0], state1);
  digitalWrite(ledPins[1], state2);
  digitalWrite(ledPins[2], state3);
  digitalWrite(ledPins[3], state4);
  
  delay(duration);
  turnAllOff();
}

// 16th Pattern: Turns on each LED sequentially for 250ms (0.25s) each
void runChasePattern() {
  for (int i = 0; i < 4; i++) {
    turnAllOff();
    digitalWrite(ledPins[i], HIGH);
    delay(250);
  }
  turnAllOff();
}

// Turns all LEDs OFF
void turnAllOff() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}