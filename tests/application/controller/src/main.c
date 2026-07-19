#include <zephyr/ztest.h>

#include "controller.h"

ZTEST_SUITE(controller, NULL, NULL, NULL, NULL, NULL);

ZTEST(controller, test_initial_state_is_init)
{
    struct controller controller;

    controller_init(&controller);

    zassert_equal(
        controller_get_state(&controller),
        STATE_INIT);

    zassert_equal(
        controller_get_active_faults(&controller),
        FAULT_NONE);

    zassert_equal(
        controller_get_latched_faults(&controller),
        FAULT_NONE);
}

ZTEST(controller, test_start_leads_to_running)
{
    struct controller controller;

    controller_init(&controller);

    controller_handle_event(
        &controller,
        EVENT_INIT_COMPLETED);

    enum state_machine_result result =
        controller_handle_event(
            &controller,
            EVENT_START);

    zassert_equal(result, SM_TRANSITION_OK);
    zassert_equal(
        controller_get_state(&controller),
        STATE_RUNNING);
}

ZTEST(controller, test_reported_fault_forces_fault_state)
{
    struct controller controller;

    controller_init(&controller);

    controller_handle_event(
        &controller,
        EVENT_INIT_COMPLETED);

    controller_handle_event(
        &controller,
        EVENT_START);

    enum fault_manager_result result =
        controller_report_fault(
            &controller,
            FAULT_OBSTACLE_TOO_CLOSE);

    zassert_equal(result, FAULT_MANAGER_OK);

    zassert_equal(
        controller_get_state(&controller),
        STATE_FAULT);

    zassert_equal(
        controller_get_active_faults(&controller),
        FAULT_OBSTACLE_TOO_CLOSE);

    zassert_equal(
        controller_get_latched_faults(&controller),
        FAULT_OBSTACLE_TOO_CLOSE);
}

ZTEST(controller, test_reset_is_denied_while_fault_is_active)
{
    struct controller controller;

    controller_init(&controller);

    controller_report_fault(
        &controller,
        FAULT_SENSOR_TIMEOUT);

    enum state_machine_result result =
        controller_handle_event(
            &controller,
            EVENT_RESET_FAULT);

    zassert_equal(
        result,
        SM_TRANSITION_DENIED);

    zassert_equal(
        controller_get_state(&controller),
        STATE_FAULT);
}

ZTEST(controller, test_valid_reset_leads_to_idle)
{
    struct controller controller;

    controller_init(&controller);

    controller_report_fault(
        &controller,
        FAULT_SENSOR_TIMEOUT);

    controller_clear_active_fault(
        &controller,
        FAULT_SENSOR_TIMEOUT);

    enum state_machine_result result =
        controller_handle_event(
            &controller,
            EVENT_RESET_FAULT);

    zassert_equal(result, SM_TRANSITION_OK);

    zassert_equal(
        controller_get_state(&controller),
        STATE_IDLE);

    zassert_equal(
        controller_get_latched_faults(&controller),
        FAULT_NONE);
}