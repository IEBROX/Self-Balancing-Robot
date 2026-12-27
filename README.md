# Self-Balancing Robot

A two-wheel self-balancing robot built using Arduino Uno, MPU6050 and L298N motor driver. The robot uses sensor readings and PID control to maintain its balance automatically.

## Components Used

- Arduino Uno
- MPU6050 Accelerometer and Gyroscope
- L298N Motor Driver
- DC Geared Motors
- Wheels
- 18650 Li-ion Batteries
- DC-DC Buck Converter
- Jumper Wires
- Cardboard Chassis

## Working Principle

The MPU6050 measures the robot's tilt and movement. Arduino processes the sensor readings using a complementary filter and PID control algorithm to adjust the motors and keep the robot balanced.

## Code

- `finallyfinalsbr.ino` - Main self-balancing robot program.
- `sbroffset.ino` - MPU6050 calibration program.

## Hardware Design

The robot chassis was designed and assembled using cardboard pieces. The structure holds the electronic components, motors and wheels.

## Project Images

### Robot Assembly

![Self-Balancing Robot](Images/robot.jpg)

### Cardboard Chassis Design

![Cardboard Chassis Pieces](Images/chassis.png)

## Circuit Diagram

The following diagram shows the connections
between Arduino Uno, MPU6050, L298N motor driver,
motors and power supply.

![Circuit Diagram](Images/circuit_diagram.png)

## Technologies Used

- Arduino IDE
- Embedded C/C++
- I2C Communication
- PID Control
- Complementary Filter

## Author

**IEBROX**

GitHub: https://github.com/IEBROX
