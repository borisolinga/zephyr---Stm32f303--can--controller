#ifndef APPLICATION_CONTROLLER_H_
#define APPLICATION_CONTROLLER_H_

#include <stdbool.h>
#include <stdint.h>

#include "application/fault_manager.h"
#include "application/state_machine.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CONTROLLER_SETPOINT_MAX 1000U
#define CONTROLLER_ADC_MIN 0
#define CONTROLLER_ADC_MAX 4095
#define CONTROLLER_TEMP_LIMIT_C 80
#define CONTROLLER_CAN_TIMEOUT_MS 100U

struct controller {
    enum controller_state state;
    struct fault_manager faults;
    uint16_t setpoint_permille;
    uint16_t output_permille;
    uint32_t last_can_rx_ms;
};

void controller_init(struct controller *controller, uint32_t now_ms);
bool controller_start(struct controller *controller);
void controller_stop(struct controller *controller);
void controller_note_can_rx(struct controller *controller, uint32_t now_ms);
void controller_set_setpoint(struct controller *controller, uint32_t setpoint_permille);
void controller_update(struct controller *controller, int32_t adc_raw, int32_t temperature_c, uint32_t now_ms);
bool controller_reset_fault(struct controller *controller);

enum controller_state controller_get_state(const struct controller *controller);
uint16_t controller_get_output(const struct controller *controller);
uint16_t controller_get_setpoint(const struct controller *controller);
bool controller_has_fault(const struct controller *controller, enum controller_fault fault);
uint32_t controller_fault_mask(const struct controller *controller);

#ifdef __cplusplus
}
#endif

#endif
