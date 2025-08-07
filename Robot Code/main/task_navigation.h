#ifndef TASK_NAVIGATION_H
#define TASK_NAVIGATION_H

// Declare the navigation states as an enum so it can be shared across files
enum NavigationState {
  STATE_FORWARD,
  STATE_FORWARD_LEFT,
  STATE_FORWARD_RIGHT,
  STATE_TURN_LEFT,
  STATE_TURN_RIGHT,
  STATE_REVERSE
};

// Externally accessible current state variable
extern NavigationState currentDriveState;

extern unsigned long turnStartTime;
extern unsigned long duration;
extern bool isTurning;

// Function declarations
void initNav();
void resetNav();
void updateObstacleState();

// Wall following nav using left wall
void obstacleAvoidanceLeft();
void wallFollowingLeft();

// Wall following nav using right wall
void obstacleAvoidanceRight();
void wallFollowingRight();

void performTurn(NavigationState direction, unsigned long durationMs);

void handleObstacleNavigation();

#endif // TASK_NAVIGATION_H
