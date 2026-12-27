# Connections

This document records the pin mapping used by the uploaded main sketch,
`finallyfinalsbr.ino`.

## 1. MPU6050 to Arduino Uno

  MPU6050   Arduino Uno
  --------- --------------------------------------------------------
  VCC       Regulated 5V, only if supported by your breakout board
  GND       GND
  SDA       A4
  SCL       A5

The main sketch uses I2C address `0x68`.

## 2. L298N to Arduino Uno

  L298N   Arduino Uno   Function
  ------- ------------- -----------------------------
  ENA     D10           Motor A speed control (PWM)
  IN1     D6            Motor A direction
  IN2     D7            Motor A direction
  ENB     D11           Motor B speed control (PWM)
  IN3     D8            Motor B direction
  IN4     D9            Motor B direction

The sketch uses `analogWrite()` on D10 and D11 for motor speed control.
If the L298N board has ENA and ENB enable jumpers installed, check the
board's documentation and remove them when the Arduino must control
those enable pins with PWM.

## 3. Motors to L298N

  L298N output    Connection
  --------------- ------------
  OUT1 and OUT2   Motor A
  OUT3 and OUT4   Motor B

If a motor rotates in the opposite direction from what the control code
expects, disconnect power first, then swap that motor's two output wires
or adjust the direction logic. Test with the wheels raised.

## 4. Power connections

The project uses a separate motor supply and a regulated logic supply.

### Motor supply

-   Battery pack positive → L298N motor supply input (`VS` / `+12V`,
    depending on board labelling).
-   Battery pack negative → L298N GND.

### Logic supply

-   Power source → DC-DC buck converter input.
-   Set and measure the buck converter output before connecting it to
    the Arduino.
-   Regulated output → Arduino supply input and MPU6050 supply, subject
    to the Arduino and sensor board's voltage requirements.

### Common ground

The grounds of the Arduino, MPU6050, L298N and buck converter must be
connected together so the control signals have a common reference.

## 5. Important power and wiring precautions

-   Confirm the actual battery-pack voltage and motor voltage/current
    ratings.
-   Do not connect the motor supply to the Arduino 5V pin.
-   Do not connect an unverified buck-converter output to the Arduino or
    MPU6050.
-   Check whether your MPU6050 breakout accepts 5V on VCC. Some boards
    do; bare MPU6050 devices do not.
-   Avoid powering the Arduino through USB and an external 5V rail at
    the same time unless the power arrangement is designed for it.
-   The L298N can become hot under load; provide ventilation and avoid
    exceeding its current and thermal limits.
-   Keep motor wires away from loose sensor wires and secure the MPU6050
    firmly to the chassis.

## 6. Pin mapping warning

This table is taken from the pin definitions in `finallyfinalsbr.ino`.
The other test sketches may use different pins. Always check the
`#define` statements and `pinMode()` calls in the sketch being uploaded
before wiring or testing.

This document is a connection reference, not a substitute for checking
the labels and datasheets of the exact modules and power components in
your build.
