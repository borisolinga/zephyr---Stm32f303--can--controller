#ifndef DOMAIN_PROTOCOL_H_
#define DOMAIN_PROTOCOL_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CAN_ID_COMMAND 0x200U
#define CAN_ID_SETPOINT 0x201U
#define CAN_ID_STATUS 0x180U
#define CAN_ID_MEASUREMENT 0x181U

enum protocol_command {
    PROTOCOL_COMMAND_STOP = 0,
    PROTOCOL_COMMAND_START = 1,
    PROTOCOL_COMMAND_RESET = 2,
};

bool protocol_decode_command(const uint8_t *payload, size_t length, enum protocol_command *command);
bool protocol_decode_setpoint(const uint8_t *payload, size_t length, uint16_t *setpoint_permille);

#ifdef __cplusplus
}
#endif

#endif
