# Components

This document lists the hardware used in the self-balancing robot.

  ------------------------------------------------------------------------
  Component                                 Quantity Purpose
  --------------------- ---------------------------- ---------------------
  Arduino Uno                                      1 Main controller;
                                                     reads the IMU and
                                                     calculates motor
                                                     corrections

  MPU6050 module                                   1 Measures acceleration
                                                     and angular velocity

  L298N motor driver                               1 Drives the two DC
                                                     motors

  DC geared motors                                 2 Move the robot to
                                                     correct its tilt

  Wheels                                           2 Provide movement and
                                                     support

  18650 Li-ion cells /                         1 set Supplies power to the
  battery pack                                       motor driver

  DC-DC buck converter                             1 Provides regulated
                                                     supply for the
                                                     controller and sensor

  Cardboard                              As required Material used to make
                                                     the prototype chassis
                                                     and component
                                                     supports

  Jumper wires                           As required Electrical
                                                     connections
  ------------------------------------------------------------------------

## Component notes

-   **Arduino Uno:** Runs the main control program.
-   **MPU6050:** Provides accelerometer and gyroscope measurements used
    to estimate the robot's tilt.
-   **L298N:** Receives direction and PWM signals from the Arduino and
    drives the motors.
-   **DC geared motors:** Move the wheels forward or backward to keep
    the robot upright.
-   **Battery pack:** Supplies the motor power. Confirm the actual pack
    voltage and motor rating before use.
-   **Buck converter:** Steps the source voltage down to a regulated
    voltage for the logic circuit.
-   **Cardboard chassis:** A low-cost prototype structure cut and
    assembled from cardboard pieces.

## Notes

This is a practical component list based on the project description and
photographs. Exact motor ratings, battery configuration, buck-converter
model and wire specifications have not been confirmed. Add those details
if they are printed on your components.

Do not assume that every 18650 cell or motor has the same
voltage/current rating. Check the labels or datasheets for the exact
parts used.
