#include "drive_motor.h"
#include "sensor.h"

#include "Arduino.h"
#include "task_ramp.h"

/// What i want to implement the ramp task to do is to check if the ramp sensors are triggered
/// If they are, then we want to drive backwards and turn around 

// if !onstacle.right && !obstacle.midright && !obstacle.midleft && !obstacle.left
//    if weight.rampLeft or weight.rampRight
//        drive backwards for 1 second
//        turn around for 1 second

/// mock pesodo code below (idk something like that)
void handleRamp() {
    if (!obstacleInfo.obstacleRight && !obstacleInfo.obstacleMidRight && !obstacleInfo.obstacleMidLeft && !obstacleInfo.obstacleLeft) {
        if (weightInfo.rampLeft || weightInfo.rampRight) {
            driveBackward();
            delay(1000);
            turnRight();
            delay(1000);
        }
    }
}

