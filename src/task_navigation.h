#ifndef TASK_NAVIGATION_H
#define TASK_NAVIGATION_H

// Declare the navigation states as an enum so it can be shared across files
typedef enum {
  STATE_FORWARD,
  STATE_FULL_FORWARD,
  STATE_FORWARD_LEFT,
  STATE_FORWARD_RIGHT,
  STATE_TURN_LEFT,
  STATE_TURN_RIGHT,
  STATE_FULL_TURN_LEFT,
  STATE_FULL_TURN_RIGHT,
  STATE_REVERSE
} drive_state_t;

typedef enum {
  STATE_WALL_FOLLOW_LEFT,
  STATE_WALL_FOLLOW_RIGHT,
  STATE_OBSTACLE_AVOIDANCE_LEFT,
  STATE_OBSTACLE_AVOIDANCE_RIGHT,
  STATE_WEIGHT_OVERRIDE_LEFT,
  STATE_WEIGHT_OVERRIDE_RIGHT,
  STATE_TURN_AROUND,
  STATE_CORRECTION,
  STATE_RETURNING_TO_BASE,
  STATE_UNSTUCKING
} navigation_state_t;

// Externally accessible current state variable
extern drive_state_t currentDriveState;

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

void performTurn(drive_state_t direction, unsigned long durationMs);

void handleNavigation();

bool getWeightDetectedLeft();

bool getWeightDetectedRight();

bool getUsingWeightOverride();

bool getInWeightMode();

bool getObstacleAvoidanceMode();

bool getWallFollowingMode();

int getTurnCount();

void resetMaxWeightSystem();

navigation_state_t getCurrentNavigationState();

drive_state_t getCurrentDriveState();

#endif // TASK_NAVIGATION_H
