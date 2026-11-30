// DC Motor Speed Control with L298N Motor Driver & Potentiometer (Arduino Uno)
//
// IMPORTANT WIRING NOTES FOR ARDUINO UNO:
// 1. Potentiometer: Arduino Uno CANNOT read analog voltage on digital pin 10.
//    Move the potentiometer middle pin (wiper) from D10 to A0!
//    (Outer pins go to 5V and GND.)
// 2. ENA (Pin 8): On Arduino Uno, hardware PWM (analogWrite) only works on
//    pins 3, 5, 6, 9, 10, 11. Pin 9 (ENB) supports smooth speed control,
//    but Pin 8 (ENA) will only act as ON/OFF unless you move ENA to pin 3, 10, or 11.

const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;

const int ENA = 8;   // Move to pin 3 (or 10/11) for smooth PWM speed on Motor A
const int ENB = 9;   // Pin 9 (~PWM) supports smooth PWM speed on Motor B

const int POT_PIN = A0; // Connect potentiometer middle pin to A0 (not D10)

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set both motors to spin forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.begin(9600);
}

void loop() {
  // Read potentiometer value (0 to 1023)
  int potValue = analogRead(POT_PIN);

  // Map to PWM speed range (0 to 255)
  int motorSpeed = map(potValue, 0, 1023, 0, 255);

  // Apply speed to both motors
  // (ENB on pin 9 gives smooth PWM; ENA on pin 8 is ON >=128 / OFF <128 unless moved to a ~PWM pin)
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  Serial.print("Pot: ");
  Serial.print(potValue);
  Serial.print(" | Speed (0-255): ");
  Serial.println(motorSpeed);

  delay(50);
}
