#include "distance_measurement.h"

#include <stddef.h>

/*
 * Vitesse du son approximative :
 *
 * 343 m/s = 343 000 mm/s
 *         = 0,343 mm/us
 *
 * L'onde effectue un aller-retour :
 *
 * distance = durée × vitesse / 2
 *
 * En calcul entier :
 *
 * distance_mm = durée_us × 343 / 2000
 */
#define SOUND_SPEED_SCALED 343U
#define DISTANCE_DIVISOR   2000U
#define ROUNDING_OFFSET    1000U

enum distance_measurement_result
distance_measurement_from_echo_us(
    uint32_t echo_duration_us,
    uint32_t *distance_mm)
{
    if (distance_mm == NULL) {
        return DISTANCE_MEASUREMENT_INVALID_ARGUMENT;
    }

    /*
     * uint64_t évite un débordement pendant
     * la multiplication.
     */
    uint64_t calculated_distance =
        ((uint64_t)echo_duration_us *
         SOUND_SPEED_SCALED +
         ROUNDING_OFFSET) /
        DISTANCE_DIVISOR;

    if ((calculated_distance < DISTANCE_MIN_MM) ||
        (calculated_distance > DISTANCE_MAX_MM)) {
        return DISTANCE_MEASUREMENT_OUT_OF_RANGE;
    }

    *distance_mm = (uint32_t)calculated_distance;

    return DISTANCE_MEASUREMENT_OK;
}