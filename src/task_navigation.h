#ifndef TASK_NAVIGATION_H
#define TASK_NAVIGATION_H

// Declare the navigation states as an enum so it can be shared across files
typedef enum {
  STATE_FORWARD,
  STATE_FORWARD_LEFT,
  STATE_FORWARD_RIGHT,
  STATE_TURN_LEFT,
  STATE_TURN_RIGHT,
  STATE_REVERSE
}NavigationState;

// Externally accessible current state variable
extern NavigationState currentDriveState;

extern unsigned long turnStartTime;
extern unsigned long duration;
extern bool isTurning;

// Function declarations
void initNav();

void resetNav();

void updateNavigationState();

// Wall following nav using left wall
void obstacleAvoidanceLeft();

void wallFollowingLeft();

// Wall following nav using right wall
void obstacleAvoidanceRight();

void wallFollowingRight();

void performTurn(NavigationState direction, unsigned long durationMs);

void handleNavigation();

bool getWeightDetectedLeft();

bool getWeightDetectedRight();

bool getUsingWeightOverride();

bool getInWeightMode();

bool getObstacleAvoidanceMode();

bool getWallFollowingMode();

NavigationState getCurrentDriveState();

#endif // TASK_NAVIGATION_H
