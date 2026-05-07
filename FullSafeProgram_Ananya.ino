#include <Servo.h>

// -------------------- PINS --------------------
const int buttonPins[4] = {2, 3, 4, 5};  // Buttons 1–4
const int redPin = A1;
const int greenPin = A2;
const int bluePin = A3;
const int servoPin = 6;

// -------------------- SERVO --------------------
Servo lockServo;
const int LOCK_POS = 0;
const int UNLOCK_POS = 90;

// -------------------- PASSWORD --------------------
const int password[4] = {1, 2, 3, 4};
int input[4];
int inputIndex = 0;

// -------------------- STATE --------------------
bool isLocked = true;

// -------------------- TIMING --------------------
unsigned long lastPressTime = 0;
const int debounceDelay = 200;

// -------------------- SETUP --------------------
void setup() {
  Serial.begin(9600);

  // Buttons
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // RGB
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Servo
  lockServo.attach(servoPin);
  lockServo.write(LOCK_POS);

  setColor(0, 0, 255); // Start locked (blue)

  Serial.println("System Ready. Press buttons...");
}

// -------------------- LOOP --------------------
void loop() {
  checkButtons();
}

// -------------------- BUTTON HANDLING --------------------
void checkButtons() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(buttonPins[i]) == HIGH) {
      if (millis() - lastPressTime > debounceDelay) {

        

        // 🔍 DEBUG OUTPUT
        Serial.print("Button ");
        Serial.print(i + 1);
        Serial.println(" pressed");

        handleInput(i + 1);
        lastPressTime = millis();
      }
    }
  }
}

void handleInput(int number) {
  input[inputIndex] = number;
  inputIndex++;

  if (inputIndex == 4) {
    verifyPassword();
    inputIndex = 0;
  }
}

// -------------------- PASSWORD CHECK --------------------
void verifyPassword() {
  bool correct = true;

  Serial.print("Entered: ");
  for (int i = 0; i < 4; i++) {
    Serial.print(input[i]);
  }
  Serial.println();

  for (int i = 0; i < 4; i++) {
    if (input[i] != password[i]) {
      correct = false;
      break;
    }
  }

  if (correct) {
    Serial.println("Correct password!");
    toggleLock();
  } else {
    Serial.println("Wrong password!");
    wrongPassword();
  }
}

// -------------------- ACTIONS --------------------
void toggleLock() {
  isLocked = !isLocked;

  if (isLocked) {
    lockServo.write(LOCK_POS);
    setColor(0, 0, 255); // Blue
    Serial.println("SAFE LOCKED");
  } else {
    lockServo.write(UNLOCK_POS);
    setColor(0, 255, 0); // Green
    Serial.println("SAFE UNLOCKED");
  }
}

void wrongPassword() {
  setColor(255, 0, 0); // Red
  delay(1000);

  if (isLocked) {
    setColor(0, 0, 255);
  } else {
    setColor(0, 255, 0);
  }
}

// -------------------- RGB CONTROL --------------------
void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}