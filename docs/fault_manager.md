# Fault Manager

## Objective

The fault manager tracks active fault causes and keeps detected faults
latched until a valid reset is accepted.

## Fault flags

- `FAULT_SENSOR_TIMEOUT`: no complete HC-SR04 echo pulse was received
  within the configured timeout.
- `FAULT_DISTANCE_OUT_OF_RANGE`: the measured distance is outside the
  supported or configured measurement range.
- `FAULT_OBSTACLE_TOO_CLOSE`: a valid distance measurement is below the
  configured safety threshold.
- `FAULT_CAN_TIMEOUT`: no valid CAN communication was received within
  the configured communication timeout.
- `FAULT_NONE`: no fault is present.

## Active and latched faults

An active fault represents a cause that is currently present.

A latched fault represents a fault that has been detected and remains
stored until a valid reset.

Clearing an active fault does not clear the corresponding latched fault.

## Reset rules

1. Reset is denied while at least one active fault remains.
2. Reset clears latched faults only when no active cause remains.
3. Multiple faults may be active and latched simultaneously.
4. Invalid fault masks must be rejected.

## Related requirements

- `REQ-F-006`: detect a missing or invalid HC-SR04 echo.
- `REQ-F-007`: enter FAULT when an obstacle is below the safety distance.
- `REQ-F-008`: detect a CAN communication timeout.
- `REQ-F-009`: keep faults latched until a valid reset.
