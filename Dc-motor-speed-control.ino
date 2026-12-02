// Minimal 100% Full-Speed Spin Test for Arduino Uno + L298N Motor Driver
// Forces both Motor A (OUT1/OUT2) and Motor B (OUT3/OUT4) to spin at full power.

const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;

const int ENA = 8;
const int ENB = 9;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Full power on both enable pins
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  // Spin both motors forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void loop() {
  // Keep pins forced HIGH/LOW continuously
}
