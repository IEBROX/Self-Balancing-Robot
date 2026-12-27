#include <Wire.h>

#define MPU_ADDR 0x68

// ================================
// MOTOR PINS
// ================================

#define ENA 10
#define IN1 6
#define IN2 7

#define ENB 11
#define IN3 8
#define IN4 9


// ================================
// SENSOR VARIABLES
// ================================

float gyroBias = 0;
float accelOffset = 0;

float filteredAngle = 0;
float filteredGyroRate = 0;

unsigned long previousTime;


// ================================
// CONTROLLER
// ================================

float targetAngle = 0.0;

float Kp = 19.0;
float Ki = 0.05;
float Kd = 4.0;

float integral = 0;


// ================================
// MOTOR SETTINGS
// ================================

int MIN_PWM = 55;


// ================================
// MOTOR A
// ================================

void motorA(int speed)
{
    speed = constrain(speed, -255, 255);

    if (speed > 0)
    {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        analogWrite(ENA, speed);
    }

    else if (speed < 0)
    {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        analogWrite(ENA, -speed);
    }

    else
    {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        analogWrite(ENA, 0);
    }
}


// ================================
// MOTOR B
// ================================

void motorB(int speed)
{
    speed = constrain(speed, -255, 255);

    if (speed > 0)
    {
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        analogWrite(ENB, speed);
    }

    else if (speed < 0)
    {
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        analogWrite(ENB, -speed);
    }

    else
    {
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        analogWrite(ENB, 0);
    }
}


// ================================
// APPLY MOTOR OUTPUT
// ================================

void setMotors(float output)
{
    output = constrain(output, -255, 255);

    // Small command = stop
    if (abs(output) < 5)
    {
        motorA(0);
        motorB(0);
        return;
    }

    // Add minimum useful PWM
    if (output > 0)
    {
        output = MIN_PWM + output;
    }
    else
    {
        output = -MIN_PWM + output;
    }

    output = constrain(output, -255, 255);

    motorA(output);
    motorB(output);
}


// ================================
// SETUP
// ================================

void setup()
{
    Wire.begin();
    Serial.begin(115200);

    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);

    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    motorA(0);
    motorB(0);


    // ============================
    // WAKE MPU6050
    // ============================

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0x00);
    Wire.endTransmission();


    // ============================
    // GYRO ±250 DEG/S
    // ============================

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x1B);
    Wire.write(0x00);
    Wire.endTransmission();


    // ============================
    // GYRO CALIBRATION
    // ============================

    Serial.println();
    Serial.println("================================");
    Serial.println("       SENSOR CALIBRATION");
    Serial.println("================================");
    Serial.println();

    Serial.println("Keep robot COMPLETELY STILL.");
    Serial.println("Do not touch it.");
    Serial.println();

    delay(2000);

    long gyroSum = 0;

    for (int i = 0; i < 2000; i++)
    {
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x43);
        Wire.endTransmission(false);

        Wire.requestFrom(MPU_ADDR, 6, true);

        int16_t gx = Wire.read() << 8 | Wire.read();
        int16_t gy = Wire.read() << 8 | Wire.read();
        int16_t gz = Wire.read() << 8 | Wire.read();

        gyroSum += gy;

        delay(2);
    }

    gyroBias =
        (gyroSum / 2000.0) / 131.0;

    Serial.print("Gyro bias = ");
    Serial.print(gyroBias);
    Serial.println(" deg/s");


    // ============================
    // ACCELEROMETER CALIBRATION
    // ============================

    Serial.println();
    Serial.println("Now place the robot UPRIGHT.");
    Serial.println("Keep it completely still.");
    Serial.println();

    delay(3000);

    float accelSum = 0;

    for (int i = 0; i < 500; i++)
    {
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x3B);
        Wire.endTransmission(false);

        Wire.requestFrom(MPU_ADDR, 6, true);

        int16_t ax = Wire.read() << 8 | Wire.read();
        int16_t ay = Wire.read() << 8 | Wire.read();
        int16_t az = Wire.read() << 8 | Wire.read();

        float accelAngle =
            atan2(-ax, az) * 180.0 / PI;

        accelSum += accelAngle;

        delay(5);
    }

    accelOffset =
        accelSum / 500.0;

    Serial.print("Accelerometer offset = ");
    Serial.print(accelOffset);
    Serial.println(" degrees");


    // ============================
    // INITIALIZE
    // ============================

    filteredAngle = 0;
    filteredGyroRate = 0;
    integral = 0;

    previousTime = micros();


    Serial.println();
    Serial.println("================================");
    Serial.println("          PID ACTIVE");
    Serial.println("================================");

    Serial.print("Kp = ");
    Serial.println(Kp);

    Serial.print("Ki = ");
    Serial.println(Ki);

    Serial.print("Kd = ");
    Serial.println(Kd);

    Serial.print("Minimum PWM = ");
    Serial.println(MIN_PWM);

    Serial.println();

    delay(1000);
}


// ================================
// LOOP
// ================================

void loop()
{

    // ============================
    // ACCELEROMETER
    // ============================

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU_ADDR, 6, true);

    int16_t ax = Wire.read() << 8 | Wire.read();
    int16_t ay = Wire.read() << 8 | Wire.read();
    int16_t az = Wire.read() << 8 | Wire.read();


    float accelAngle =
        atan2(-ax, az) * 180.0 / PI;

    accelAngle -= accelOffset;


    // ============================
    // GYROSCOPE
    // ============================

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x43);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU_ADDR, 6, true);

    int16_t gx = Wire.read() << 8 | Wire.read();
    int16_t gy = Wire.read() << 8 | Wire.read();
    int16_t gz = Wire.read() << 8 | Wire.read();


    float gyroRate =
        gy / 131.0;

    gyroRate -= gyroBias;


    // ============================
    // TIME
    // ============================

    unsigned long currentTime = micros();

    float dt =
        (currentTime - previousTime)
        / 1000000.0;

    previousTime = currentTime;


    // ============================
    // COMPLEMENTARY FILTER
    // ============================

    filteredAngle =
        0.98 *
        (filteredAngle + gyroRate * dt)
        +
        0.02 * accelAngle;


    // ============================
    // P TERM
    // ============================

    float error =
        targetAngle - filteredAngle;

    float P =
        Kp * error;


    // ============================
    // I TERM
    // ============================

    integral += error * dt;

    float I =
        Ki * integral;


    // ============================
    // D TERM
    // ============================

    filteredGyroRate =
        0.7 * filteredGyroRate
        + 0.3 * gyroRate;

    float D =
        -Kd * filteredGyroRate;


    // ============================
    // PID CONTROLLER
    // ============================

    float output =
        P + I + D;


    // ============================
    // SEND TO MOTORS
    // ============================

    setMotors(output);


    // ============================
    // DEBUG
    // ============================

    Serial.print("Angle: ");
    Serial.print(filteredAngle, 2);

    Serial.print(" | Gyro: ");
    Serial.print(gyroRate, 2);

    Serial.print(" | P: ");
    Serial.print(P, 2);

    Serial.print(" | I: ");
    Serial.print(I, 2);

    Serial.print(" | D: ");
    Serial.print(D, 2);

    Serial.print(" | Output: ");
    Serial.println(output, 2);
}
