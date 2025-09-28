#ifndef TASK_NAVIGATION_H
#define TASK_NAVIGATION_H

// -------------------------------
// Navigation state (shared enum)
// -------------------------------
typedef enum {
  STATE_FORWARD,
  STATE_FORWARD_LEFT,
  STATE_FORWARD_RIGHT,
  STATE_TURN_LEFT,
  STATE_TURN_RIGHT,
  STATE_REVERSE
} NavigationState;

// -------------------------------
// Public nav status
// -------------------------------
extern NavigationState currentDriveState;

extern unsigned long turnStartTime;
extern unsigned long duration;
extern bool isTurning;

typedef enum {
  none,
  left,
  right
} weight_location_t;

extern weight_location_t weightPosition;

void initNav(void);
void resetNav(void);
void updateNavigationState(void);

void obstacleAvoidanceLeft(void);
void wallFollowingLeft(void);
void obstacleAvoidanceRight(void);
void wallFollowingRight(void);


void performTurn(NavigationState direction, unsigned long durationMs);


void handleNavigation(void);

void weightSeen(void);
void weightAlignAssist(void);

#endif // TASK_NAVIGATION_H

