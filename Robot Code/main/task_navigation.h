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

// Function declarations
void initNav();
void updateObstacleState();
void wallFollowingLeft();
void wallFollowingRight();
void handleObstacleNavigation();

#endif // TASK_NAVIGATION_H
