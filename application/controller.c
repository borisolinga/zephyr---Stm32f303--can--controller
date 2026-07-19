#include "controller.h"

#include <stddef.h>

void controller_init(struct controller *controller)
{
    if (controller == NULL) {
        return;
    }

    state_machine_init(&controller->machine);
    fault_manager_init(&controller->faults);
}

enum state_machine_result controller_handle_event(
    struct controller *controller,
    enum controller_event event)
{
    if (controller == NULL) {
        return SM_ERROR;
    }

    /*
     * RESET demande d'abord l'autorisation du Fault Manager.
     */
    if (event == EVENT_RESET_FAULT) {
        enum fault_manager_result result =
            fault_manager_reset(&controller->faults);

        if (result == FAULT_MANAGER_RESET_DENIED) {
            return SM_TRANSITION_DENIED;
        }

        if (result != FAULT_MANAGER_OK) {
            return SM_ERROR;
        }
    }

    bool fault_active =
        fault_manager_has_active_faults(
            &controller->faults);

    return state_machine_handle_event(
        &controller->machine,
        event,
        fault_active);
}

enum fault_manager_result controller_report_fault(
    struct controller *controller,
    fault_mask_t faults)
{
    if (controller == NULL) {
        return FAULT_MANAGER_INVALID_ARGUMENT;
    }

    enum fault_manager_result result =
        fault_manager_report(
            &controller->faults,
            faults);

    if (result != FAULT_MANAGER_OK) {
        return result;
    }

    /*
     * La présence d'un défaut est prioritaire :
     * la machine doit immédiatement passer en FAULT.
     */
    (void)state_machine_handle_event(
        &controller->machine,
        EVENT_FAULT_DETECTED,
        true);

    return FAULT_MANAGER_OK;
}

enum fault_manager_result controller_clear_active_fault(
    struct controller *controller,
    fault_mask_t faults)
{
    if (controller == NULL) {
        return FAULT_MANAGER_INVALID_ARGUMENT;
    }

    return fault_manager_clear_active(
        &controller->faults,
        faults);
}

enum controller_state controller_get_state(
    const struct controller *controller)
{
    if (controller == NULL) {
        return STATE_FAULT;
    }

    return state_machine_get_state(
        &controller->machine);
}

fault_mask_t controller_get_active_faults(
    const struct controller *controller)
{
    if (controller == NULL) {
        return FAULT_NONE;
    }

    return fault_manager_get_active(
        &controller->faults);
}

fault_mask_t controller_get_latched_faults(
    const struct controller *controller)
{
    if (controller == NULL) {
        return FAULT_NONE;
    }

    return fault_manager_get_latched(
        &controller->faults);
}