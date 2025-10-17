// DriveMotor.h
#ifndef DRIVEMOTOR_H
#define DRIVEMOTOR_H

// Initializes the drive motor system
void initDriveMotor();

// Functions to control the drive motors
void driveFullForward();         // Drives the robot forward at full speed
void driveFullBackward();        // Drives the robot backward at full speed
void driveForward();              // Drives the robot forward
void driveBackward();             // Drives the robot backward
void turnRight();                // Turns the robot right
void turnLeft();                 // Turns the robot left
void fullTurnRight();            // Full speed turn right
void fullTurnLeft();             // Full speed turn left
void driveForwardLeft();           // Drives the robot forward left
void driveForwardRight();          // Drives the robot forward right
// Stops the drive motors
void stopMotors();
#endif // DRIVEMOTOR_H