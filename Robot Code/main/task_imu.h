#ifndef TASK_IMU_H
#define TASK_IMU_H

typedef enum {
  TASK_IMU_RAMP_FLAT = 0,
  TASK_IMU_RAMP_CLIMBING = 1,
  TASK_IMU_RAMP_DESCENDING = 2
} task_imu_ramp_state_t;

#endif //TASK_IMU_H