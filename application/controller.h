#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "fault_manager.h"
#include "state_machine.h"

struct controller {
    struct state_machine machine;
    struct fault_manager faults;
};

void controller_init(struct controller *controller);

enum state_machine_result controller_handle_event(
    struct controller *controller,
    enum controller_event event);

enum fault_manager_result controller_report_fault(
    struct controller *controller,
    fault_mask_t faults);

enum fault_manager_result controller_clear_active_fault(
    struct controller *controller,
    fault_mask_t faults);

enum controller_state controller_get_state(
    const struct controller *controller);

fault_mask_t controller_get_active_faults(
    const struct controller *controller);

fault_mask_t controller_get_latched_faults(
    const struct controller *controller);

#endif