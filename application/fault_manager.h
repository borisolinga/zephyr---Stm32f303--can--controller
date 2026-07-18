#ifndef FAULT_MANAGER_H
#define FAULT_MANAGER_H

#include <stdbool.h>

#include "fault_types.h"

enum fault_manager_result {
    FAULT_MANAGER_OK,
    FAULT_MANAGER_RESET_DENIED,
    FAULT_MANAGER_INVALID_ARGUMENT
};

struct fault_manager {
    fault_mask_t active_faults;
    fault_mask_t latched_faults;
};

void fault_manager_init(struct fault_manager *manager);

enum fault_manager_result fault_manager_report(
    struct fault_manager *manager,
    fault_mask_t faults);

enum fault_manager_result fault_manager_clear_active(
    struct fault_manager *manager,
    fault_mask_t faults);

enum fault_manager_result fault_manager_reset(
    struct fault_manager *manager);

fault_mask_t fault_manager_get_active(
    const struct fault_manager *manager);

fault_mask_t fault_manager_get_latched(
    const struct fault_manager *manager);

bool fault_manager_has_active_faults(
    const struct fault_manager *manager);

bool fault_manager_has_latched_faults(
    const struct fault_manager *manager);

#endif