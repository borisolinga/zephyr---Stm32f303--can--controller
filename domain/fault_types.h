#ifndef FAULT_TYPES_H
#define FAULT_TYPES_H

#include <stdint.h>

typedef uint8_t fault_mask_t; // Type to represent a fault mask, allowing for up to 8 different fault flags

enum fault_flag {
    FAULT_NONE                  = 0U,
    FAULT_SENSOR_TIMEOUT        = (1U << 0),
    FAULT_DISTANCE_OUT_OF_RANGE = (1U << 1),
    FAULT_OBSTACLE_TOO_CLOSE    = (1U << 2),
    FAULT_CAN_TIMEOUT           = (1U << 3),

    FAULT_ALL =
        FAULT_SENSOR_TIMEOUT |
        FAULT_DISTANCE_OUT_OF_RANGE |
        FAULT_OBSTACLE_TOO_CLOSE |
        FAULT_CAN_TIMEOUT
};

#endif