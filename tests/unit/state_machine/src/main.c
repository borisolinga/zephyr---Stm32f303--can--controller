#include <zephyr/ztest.h>

#include "state_machine.h"

ZTEST_SUITE(state_machine, NULL, NULL, NULL, NULL, NULL);

ZTEST(state_machine, test_initial_state_is_init)
{
    struct state_machine machine;

    state_machine_init(&machine);

    zassert_equal(
        state_machine_get_state(&machine),
        STATE_INIT);
}

ZTEST(state_machine, test_init_completed_leads_to_idle)
{
    struct state_machine machine;

    state_machine_init(&machine);

    enum state_machine_result result =
        state_machine_handle_event(
            &machine,
            EVENT_INIT_COMPLETED,
            false);

    zassert_equal(result, SM_TRANSITION_OK);
    zassert_equal(machine.state, STATE_IDLE);
}

ZTEST(state_machine, test_start_leads_to_running)
{
    struct state_machine machine;

    state_machine_init(&machine);

    state_machine_handle_event(
        &machine,
        EVENT_INIT_COMPLETED,
        false);

    enum state_machine_result result =
        state_machine_handle_event(
            &machine,
            EVENT_START,
            false);

    zassert_equal(result, SM_TRANSITION_OK);
    zassert_equal(machine.state, STATE_RUNNING);
}

ZTEST(state_machine, test_stop_leads_to_idle)
{
    struct state_machine machine;

    state_machine_init(&machine);
    state_machine_handle_event(
        &machine,
        EVENT_INIT_COMPLETED,
        false);
    state_machine_handle_event(
        &machine,
        EVENT_START,
        false);

    state_machine_handle_event(
        &machine,
        EVENT_STOP,
        false);

    zassert_equal(machine.state, STATE_IDLE);
}

ZTEST(state_machine, test_fault_forces_fault_state)
{
    struct state_machine machine;

    state_machine_init(&machine);
    state_machine_handle_event(
        &machine,
        EVENT_INIT_COMPLETED,
        false);
    state_machine_handle_event(
        &machine,
        EVENT_START,
        false);

    state_machine_handle_event(
        &machine,
        EVENT_STOP,
        true);

    zassert_equal(machine.state, STATE_FAULT);
}

ZTEST(state_machine, test_reset_is_denied_when_fault_remains_active)
{
    struct state_machine machine;

    state_machine_init(&machine);

    state_machine_handle_event(
        &machine,
        EVENT_START,
        true);

    enum state_machine_result result =
        state_machine_handle_event(
            &machine,
            EVENT_RESET_FAULT,
            true);

    zassert_equal(result, SM_TRANSITION_DENIED);
    zassert_equal(machine.state, STATE_FAULT);
}

ZTEST(state_machine, test_reset_leads_to_idle_when_fault_is_cleared)
{
    struct state_machine machine;

    state_machine_init(&machine);

    state_machine_handle_event(
        &machine,
        EVENT_START,
        true);

    enum state_machine_result result =
        state_machine_handle_event(
            &machine,
            EVENT_RESET_FAULT,
            false);

    zassert_equal(result, SM_TRANSITION_OK);
    zassert_equal(machine.state, STATE_IDLE);
}