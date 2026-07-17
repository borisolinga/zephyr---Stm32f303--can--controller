#ifndef APPLICATION_FAULT_MANAGER_H_
#define APPLICATION_FAULT_MANAGER_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum controller_fault {
    FAULT_SENSOR_RANGE = 1U << 0,
    FAULT_OVERTEMP = 1U << 1,
    FAULT_CAN_TIMEOUT = 1U << 2,
};

struct fault_manager {
    uint32_t active_faults;
    uint32_t latched_faults;
};

void fault_manager_init(struct fault_manager *faults);
void fault_manager_set(struct fault_manager *faults, enum controller_fault fault);
void fault_manager_clear_active(struct fault_manager *faults, enum controller_fault fault);
bool fault_manager_has(const struct fault_manager *faults, enum controller_fault fault);
bool fault_manager_any(const struct fault_manager *faults);
bool fault_manager_reset_if_safe(struct fault_manager *faults);
uint32_t fault_manager_active_mask(const struct fault_manager *faults);

#ifdef __cplusplus
}
#endif

#endif
