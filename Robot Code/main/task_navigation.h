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


#ifndef WEIGHT_SEEN_THRESHOLD
#define WEIGHT_SEEN_THRESHOLD   370   
#endif

#ifndef WEIGHT_ALIGN_DEADBAND
#define WEIGHT_ALIGN_DEADBAND    150
#endif


void initNav(void);
void resetNav(void);
void updateNavigationState(void);

void obstacleAvoidanceLeft(void);
void wallFollowingLeft(void);
void obstacleAvoidanceRight(void);
void wallFollowingRight(void);


void performTurn(NavigationState direction, unsigned long durationMs);


void handleNavigation(void);

bool weightSeen(void);
void weightAlignAssist(void);

#endif // TASK_NAVIGATION_H

