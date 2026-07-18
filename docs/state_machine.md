# Controller State Machine

## Objective

The state machine controls the system's operation and ensures that the
PWM output remains in a safe state whenever a fault is present.

## States

- `INIT`: The system is being initialized. The PWM output is set to zero.
- `IDLE`: The system is ready but not running. The PWM output is set to zero.
- `RUNNING`: The system is operating. The PWM output is determined by the setpoint.
- `FAULT`: A fault has been detected and latched. The PWM output is forced to zero.

## Events

- `EVENT_INIT_COMPLETED`
- `EVENT_START`
- `EVENT_STOP`
- `EVENT_RESET_FAULT`

## Safety Rules

1. An active fault has priority over all other events.
2. An active fault causes a transition to the `FAULT` state.
3. A `START` request is rejected while a fault is active.
4. A `RESET_FAULT` request is rejected if the cause of the fault is still present.
5. An invalid state causes a fail-safe transition to the `FAULT` state.

## Related Requirements

- `REQ-F-001`: The controller shall enter the `IDLE` state after successful initialization.
- `REQ-F-002`: The controller shall reject a `START` request while a fault is active.
- `REQ-F-005`: The controller shall force the PWM output to zero in every state except `RUNNING`.
- `REQ-F-009`: The controller shall remain in the `FAULT` state until a valid `RESET_FAULT` request is received.
