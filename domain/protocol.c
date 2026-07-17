#include "domain/protocol.h"

bool protocol_decode_command(const uint8_t *payload, size_t length, enum protocol_command *command)
{
    if (payload == NULL || command == NULL || length != 1U) {
        return false;
    }

    if (payload[0] > (uint8_t)PROTOCOL_COMMAND_RESET) {
        return false;
    }

    *command = (enum protocol_command)payload[0];
    return true;
}

bool protocol_decode_setpoint(const uint8_t *payload, size_t length, uint16_t *setpoint_permille)
{
    if (payload == NULL || setpoint_permille == NULL || length != 2U) {
        return false;
    }

    *setpoint_permille = (uint16_t)payload[0] | ((uint16_t)payload[1] << 8);
    return true;
}
