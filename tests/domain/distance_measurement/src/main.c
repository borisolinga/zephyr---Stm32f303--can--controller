#include <zephyr/ztest.h>

#include "distance_measurement.h"

ZTEST_SUITE(
    distance_measurement,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL);

ZTEST(
    distance_measurement,
    test_1166_us_is_approximately_200_mm)
{
    uint32_t distance_mm = 0U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            1166U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OK);

    zassert_equal(distance_mm, 200U);
}

ZTEST(
    distance_measurement,
    test_5831_us_is_approximately_1000_mm)
{
    uint32_t distance_mm = 0U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            5831U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OK);

    zassert_equal(distance_mm, 1000U);
}

ZTEST(
    distance_measurement,
    test_minimum_distance_is_accepted)
{
    uint32_t distance_mm = 0U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            117U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OK);

    zassert_equal(distance_mm, 20U);
}

ZTEST(
    distance_measurement,
    test_maximum_distance_is_accepted)
{
    uint32_t distance_mm = 0U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            23323U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OK);

    zassert_equal(distance_mm, 4000U);
}

ZTEST(
    distance_measurement,
    test_distance_below_minimum_is_rejected)
{
    uint32_t distance_mm = 123U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            100U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OUT_OF_RANGE);

    /*
     * La sortie ne doit pas être modifiée
     * lorsque la conversion est refusée.
     */
    zassert_equal(distance_mm, 123U);
}

ZTEST(
    distance_measurement,
    test_distance_above_maximum_is_rejected)
{
    uint32_t distance_mm = 123U;

    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            24000U,
            &distance_mm);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_OUT_OF_RANGE);

    zassert_equal(distance_mm, 123U);
}

ZTEST(
    distance_measurement,
    test_null_output_pointer_is_rejected)
{
    enum distance_measurement_result result =
        distance_measurement_from_echo_us(
            1166U,
            NULL);

    zassert_equal(
        result,
        DISTANCE_MEASUREMENT_INVALID_ARGUMENT);
}