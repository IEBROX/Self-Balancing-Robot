// ==========================================
// L298N MOTOR DRIVER TEST
// Arduino UNO + L298N + 2 DC Motors
// ==========================================

// Left motor
#define ENA 10
#define IN1 6
#define IN2 7

// Right motor
#define ENB 11
#define IN3 8
#define IN4 9

void setup() {

  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Make sure motors are initially stopped
  stopMotors();

  Serial.println("L298N Motor Driver Test");
  Serial.println("=======================");
  delay(2000);
}

void loop() {

  // --------------------------------
  // TEST 1: Both motors FORWARD
  // --------------------------------

  Serial.println("Both motors FORWARD");

  motorForward(150);

  delay(2000);

  stopMotors();

  delay(1000);


  // --------------------------------
  // TEST 2: Both motors BACKWARD
  // --------------------------------

  Serial.println("Both motors BACKWARD");

  motorBackward(150);

  delay(2000);

  stopMotors();

  delay(1000);


  // --------------------------------
  // TEST 3: Left motor only
  // --------------------------------

  Serial.println("LEFT motor only");

  leftMotorForward(150);

  delay(2000);

  stopMotors();

  delay(1000);


  // --------------------------------
  // TEST 4: Right motor only
  // --------------------------------

  Serial.println("RIGHT motor only");

  rightMotorForward(150);

  delay(2000);

  stopMotors();

  delay(1000);


  // --------------------------------
  // TEST 5: Slow speed
  // --------------------------------

  Serial.println("Both motors slow");

  motorForward(80);

  delay(2000);

  stopMotors();

  delay(1000);


  // --------------------------------
  // TEST 6: Higher speed
  // --------------------------------

  Serial.println("Both motors faster");

  motorForward(220);

  delay(2000);

  stopMotors();

  delay(2000);
}


// ==========================================
// BOTH MOTORS FORWARD
// ==========================================

void motorForward(int speed) {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}


// ==========================================
// BOTH MOTORS BACKWARD
// ==========================================

void motorBackward(int speed) {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}


// ==========================================
// LEFT MOTOR FORWARD
// ==========================================

void leftMotorForward(int speed) {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  analogWrite(ENA, speed);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENB, 0);
}


// ==========================================
// RIGHT MOTOR FORWARD
// ==========================================

void rightMotorForward(int speed) {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  analogWrite(ENA, 0);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENB, speed);
}


// ==========================================
// STOP BOTH MOTORS
// ==========================================

void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}