// DC Motor Speed Control with L298N Motor Driver & Potentiometer (Arduino Uno)
//
// - Motor always turns (minimum PWM = 90/255 so it never stalls) and speed is
//   controlled smoothly from slow to full speed with the potentiometer.
// - ENA on Pin 8 uses 500 Hz software PWM (Uno Pin 8 has no hardware PWM).
// - ENB on Pin 9 uses hardware PWM.
// - Potentiometer middle pin MUST be connected to A0 (Uno D10 cannot read analog).

const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;

const int ENA = 8;
const int ENB = 9;

const int POT_PIN = A0; // Connect potentiometer middle pin to A0 (outer pins to 5V & GND)

const int MIN_SPEED = 90; // Minimum PWM (0-255) so motor keeps turning at lowest pot setting
const unsigned long PWM_PERIOD_US = 2000; // 500 Hz software PWM for ENA (pin 8)

int motorSpeed = MIN_SPEED;
unsigned long lastReadMs = 0;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set both motors to spin forward at all times
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.begin(9600);
}

void loop() {
  unsigned long nowMs = millis();
  if (nowMs - lastReadMs >= 100) {
    lastReadMs = nowMs;

    int potValue = analogRead(POT_PIN);
    motorSpeed = map(potValue, 0, 1023, MIN_SPEED, 255);

    // Hardware PWM on ENB (Pin 9)
    analogWrite(ENB, motorSpeed);

    Serial.print("Pot: ");
    Serial.print(potValue);
    Serial.print(" | Speed: ");
    Serial.println(motorSpeed);
  }

  // 500 Hz software PWM on ENA (Pin 8) so Motor A also has smooth speed control
  unsigned long phase = micros() % PWM_PERIOD_US;
  unsigned long onTime = (unsigned long)motorSpeed * PWM_PERIOD_US / 255UL;
  digitalWrite(ENA, (phase < onTime) ? HIGH : LOW);
}
