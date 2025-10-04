
// --- Pin Definitions ---
const int motorPin1 = 8;
const int motorPin2 = 9;
const int buzzerPin = 4;

// --- NEW: Variables for non-blocking beep ---
bool isAsleep = false;             // Tracks the overall system state
unsigned long previousMillis = 0;  // Stores the last time the buzzer state was changed
const long beepDuration = 200;     // How long the beep stays ON (in milliseconds)
const long pauseDuration = 500;    // How long the beep stays OFF
bool beepState = LOW;              // Current state of the beep (ON or OFF)

void setup() {
  Serial.begin(9600); 
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Default state on power-up: Everything OFF
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(buzzerPin, LOW);
}

void handleBeeping() {
  // Only try to beep if the system is in the 'Asleep' state
  if (!isAsleep) {
    digitalWrite(buzzerPin, LOW); // Make sure buzzer is off if not asleep
    return;
  }

  unsigned long currentMillis = millis();

  // Check if it's time to toggle the buzzer state
  if (beepState == HIGH && currentMillis - previousMillis >= beepDuration) {
    previousMillis = currentMillis;
    beepState = LOW;
    digitalWrite(buzzerPin, beepState);
  } else if (beepState == LOW && currentMillis - previousMillis >= pauseDuration) {
    previousMillis = currentMillis;
    beepState = HIGH;
    digitalWrite(buzzerPin, beepState);
  }
}

void loop() {
  // Handle the beeping logic on every single loop iteration
  handleBeeping();

  // Check for commands from Python
  if (Serial.available() > 0) {
    char command = Serial.read();

    if (command == '1') { // AWAKE
      isAsleep = false;
      digitalWrite(motorPin1, HIGH);
      digitalWrite(motorPin2, LOW);
    } 
    else if (command == '0') { // ASLEEP
      isAsleep = true;
      digitalWrite(motorPin1, LOW);
      digitalWrite(motorPin2, LOW);
    }
    else if (command == '2') { // SHUTDOWN
      isAsleep = false;
      digitalWrite(motorPin1, LOW);
      digitalWrite(motorPin2, LOW);
    }
  }
}