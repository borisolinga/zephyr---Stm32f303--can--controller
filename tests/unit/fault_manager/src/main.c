#include <zephyr/ztest.h>

#include "fault_manager.h"

ZTEST_SUITE(fault_manager, NULL, NULL, NULL, NULL, NULL);

ZTEST(fault_manager, test_init_clears_all_faults)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_NONE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_NONE);

    zassert_false(
        fault_manager_has_active_faults(&manager));

    zassert_false(
        fault_manager_has_latched_faults(&manager));
}

ZTEST(fault_manager, test_report_sets_active_and_latched)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    enum fault_manager_result result =
        fault_manager_report(
            &manager,
            FAULT_OBSTACLE_TOO_CLOSE);

    zassert_equal(result, FAULT_MANAGER_OK);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_OBSTACLE_TOO_CLOSE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_OBSTACLE_TOO_CLOSE);
}

ZTEST(fault_manager, test_clear_active_keeps_fault_latched)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    fault_manager_report(
        &manager,
        FAULT_SENSOR_TIMEOUT);

    fault_manager_clear_active(
        &manager,
        FAULT_SENSOR_TIMEOUT);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_NONE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_SENSOR_TIMEOUT);
}

ZTEST(fault_manager, test_reset_is_denied_while_fault_is_active)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    fault_manager_report(
        &manager,
        FAULT_CAN_TIMEOUT);

    enum fault_manager_result result =
        fault_manager_reset(&manager);

    zassert_equal(
        result,
        FAULT_MANAGER_RESET_DENIED);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_CAN_TIMEOUT);
}

ZTEST(fault_manager, test_reset_clears_latched_faults_when_safe)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    fault_manager_report(
        &manager,
        FAULT_OBSTACLE_TOO_CLOSE);

    fault_manager_clear_active(
        &manager,
        FAULT_OBSTACLE_TOO_CLOSE);

    enum fault_manager_result result =
        fault_manager_reset(&manager);

    zassert_equal(result, FAULT_MANAGER_OK);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_NONE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_NONE);
}

ZTEST(fault_manager, test_multiple_faults_are_accumulated)
{
    struct fault_manager manager;

    const fault_mask_t faults =
        FAULT_SENSOR_TIMEOUT |
        FAULT_CAN_TIMEOUT;

    fault_manager_init(&manager);

    fault_manager_report(&manager, faults);

    zassert_equal(
        fault_manager_get_active(&manager),
        faults);

    zassert_equal(
        fault_manager_get_latched(&manager),
        faults);
}

ZTEST(fault_manager, test_clearing_one_keeps_other_active)
{
    struct fault_manager manager;

    const fault_mask_t faults =
        FAULT_SENSOR_TIMEOUT |
        FAULT_CAN_TIMEOUT;

    fault_manager_init(&manager);
    fault_manager_report(&manager, faults);

    fault_manager_clear_active(
        &manager,
        FAULT_SENSOR_TIMEOUT);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_CAN_TIMEOUT);

    zassert_equal(
        fault_manager_get_latched(&manager),
        faults);
}

ZTEST(fault_manager, test_unknown_fault_mask_is_rejected)
{
    struct fault_manager manager;

    const fault_mask_t unknown_fault =
        (fault_mask_t)(1U << 7);

    fault_manager_init(&manager);

    enum fault_manager_result result =
        fault_manager_report(
            &manager,
            unknown_fault);

    zassert_equal(
        result,
        FAULT_MANAGER_INVALID_ARGUMENT);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_NONE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_NONE);
}

ZTEST(fault_manager, test_distance_out_of_range_is_latched)
{
    struct fault_manager manager;

    fault_manager_init(&manager);

    enum fault_manager_result result =
        fault_manager_report(
            &manager,
            FAULT_DISTANCE_OUT_OF_RANGE);

    zassert_equal(result, FAULT_MANAGER_OK);

    zassert_equal(
        fault_manager_get_active(&manager),
        FAULT_DISTANCE_OUT_OF_RANGE);

    zassert_equal(
        fault_manager_get_latched(&manager),
        FAULT_DISTANCE_OUT_OF_RANGE);
}