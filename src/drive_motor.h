// DriveMotor.h
#ifndef DRIVEMOTOR_H
#define DRIVEMOTOR_H

// Initializes the drive motor system
void initDriveMotor();

// Functions to control the drive motors
void driveForward();              // Drives the robot forward
void driveBackward();             // Drives the robot backward
void turnRight();                // Turns the robot right
void turnLeft();                 // Turns the robot left
void driveForwardLeft();           // Drives the robot forward left
void driveForwardRight();          // Drives the robot forward right
void shakeMotors();
// Stops the drive motors
void stopMotors();
#endif // DRIVEMOTOR_H