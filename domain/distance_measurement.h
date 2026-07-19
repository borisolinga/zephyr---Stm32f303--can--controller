#ifndef DISTANCE_MEASUREMENT_H
#define DISTANCE_MEASUREMENT_H

#include <stdint.h>

#define DISTANCE_MIN_MM 20U // Minimum measurable distance in millimeters (20 mm)
#define DISTANCE_MAX_MM 4000U // Maximum measurable distance in millimeters (4000 mm)

enum distance_measurement_result {
    DISTANCE_MEASUREMENT_OK,
    DISTANCE_MEASUREMENT_INVALID_ARGUMENT,
    DISTANCE_MEASUREMENT_OUT_OF_RANGE
};

enum distance_measurement_result
distance_measurement_from_echo_us(
    uint32_t echo_duration_us,
    uint32_t *distance_mm);

#endif