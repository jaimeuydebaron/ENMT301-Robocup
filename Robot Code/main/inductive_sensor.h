#ifndef INDUCTIVE_SENSOR_H
#define INDUCTIVE_SENSOR_H

typedef enum {
    REAL_WEIGHT,
    FAKE_WEIGHT
} weight_type_t;

weight_type_t getInductiveSensor();

#endif // INDUCTIVE_SENSOR_H
