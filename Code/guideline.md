# Code Guide

This folder contains the Arduino sketches used while building and
testing the self-balancing robot.

## Files

### `finallyfinalsbr.ino` --- Main self-balancing program

This is the main program intended to run the robot.

It: - communicates with the MPU6050 through I2C using `Wire.h`; - reads
accelerometer and gyroscope values directly from MPU6050 registers; -
calibrates the gyroscope and accelerometer at startup; - combines sensor
readings using a complementary filter; - calculates a PID-style control
output; - controls both DC motors through the L298N using direction pins
and PWM; - prints angle, gyro rate, PID terms and motor output to the
Serial Monitor.

**How to use it** 1. Connect the Arduino Uno, MPU6050, L298N and motors
according to `connections.md`. 2. Open `finallyfinalsbr.ino` in Arduino
IDE. 3. Select **Arduino Uno** and the correct COM port. 4. Upload the
sketch. 5. Open Serial Monitor at **115200 baud**. 6. Keep the robot
still during the gyro calibration prompt. 7. Place the robot upright and
keep it still during accelerometer calibration. 8. Once the program
reports that PID is active, place the robot in a safe test position and
tune it carefully.

**Important:** The robot must be held or supported during initial
testing. Keep fingers, wires and loose objects away from the wheels. If
the motor direction is wrong, disconnect power and correct the motor
wiring or direction logic before another test.

The current sketch uses these initial control values: - Target angle:
`0.0` - `Kp = 19.0` - `Ki = 0.05` - `Kd = 4.0` - Minimum PWM: `55`

These are the values in the uploaded sketch, not universal settings.
Changing the chassis, motor, battery or sensor mounting can require
retuning.

### `MPU6050reading.ino` --- Sensor reading test

Use this sketch as a first check of the MPU6050 before running the
balancing program. It is intended to read and display sensor data so
that the sensor connection and changing readings can be checked.

**How to use it** 1. Connect the MPU6050 to the Arduino Uno using the
I2C connections in `connections.md`. 2. Open `MPU6050reading.ino` in
Arduino IDE. 3. Select Arduino Uno and the correct COM port, then
upload. 4. Open Serial Monitor and use the baud rate set in that sketch.
5. Keep the sensor still, then gently tilt it and check that the
readings change.

Use the actual `Serial.begin(...)` value in the sketch to set the Serial
Monitor baud rate.

### `motortest.ino` --- Motor and driver test

Use this sketch to check the L298N and both DC motors independently of
the balancing algorithm. It is a hardware test, not the program that
balances the robot.

**How to use it** 1. Raise the robot so its wheels can spin freely. 2.
Check the motor supply and common ground. 3. Open `motortest.ino`,
select Arduino Uno and the correct COM port, then upload. 4. Observe
each motor's direction and response. 5. If a motor spins in the wrong
direction, disconnect power before changing its output wires or
direction logic.

Check the pin definitions in this sketch before connecting anything. Do
not assume its pin mapping is identical to `finallyfinalsbr.ino`.

### `sbroffset.ino` --- MPU6050 offset calibration

This sketch calibrates the MPU6050's accelerometer and gyroscope offsets
using the I2Cdev and MPU6050 libraries.

It: - takes a set of sensor readings and averages them; - calculates
accelerometer and gyroscope offsets; - applies the offsets and repeats
measurements until the readings are within the configured deadzones; -
prints the final offsets and sensor readings in the Serial Monitor.

**How to use it** 1. Install the **I2Cdev** and **MPU6050** libraries
required by this sketch. 2. Connect the MPU6050 to the Arduino Uno over
I2C. 3. Keep the sensor flat, still and untouched as instructed by the
sketch. 4. Upload `sbroffset.ino`. 5. Open Serial Monitor at **115200
baud**. 6. Send a character to start the calibration. 7. Wait for
`FINISHED!` and record the six offsets printed by the sketch.

This calibration sketch is separate from the main program. The current
`finallyfinalsbr.ino` performs its own startup gyro and accelerometer
calibration; it does not automatically load the six offsets printed by
`sbroffset.ino`.

## Recommended testing order

1.  `MPU6050reading.ino` --- confirm the sensor is communicating and
    producing readings.
2.  `sbroffset.ino` --- run the separate offset-calibration procedure if
    needed.
3.  `motortest.ino` --- confirm motor direction and driver operation
    with the wheels raised.
4.  `finallyfinalsbr.ino` --- upload and test the complete balancing
    program.

## Libraries

-   `finallyfinalsbr.ino`: uses the Arduino `Wire` library, included
    with the Arduino platform.
-   `sbroffset.ino`: requires `Wire`, `I2Cdev` and `MPU6050`.
-   Check the `#include` lines at the top of `MPU6050reading.ino` and
    `motortest.ino` for any additional dependencies.

## Safety and troubleshooting

-   Test with the wheels lifted before placing the robot on the floor.
-   Keep the MPU6050 firmly mounted and aligned with the robot.
-   Keep the robot still during startup calibration.
-   Confirm motor polarity and pin mapping before enabling the motors.
-   Use a suitable motor supply and a regulated logic supply.
-   Connect all grounds together.
-   Do not power motors from the Arduino 5V pin.
-   If the robot immediately drives away instead of correcting its tilt,
    stop it and check sensor orientation, motor direction and control
    sign.
-   Change one PID value at a time and record each change.
