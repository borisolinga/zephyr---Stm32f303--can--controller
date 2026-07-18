#include "state_machine.h"

#include <stddef.h> // For NULL

void state_machine_init(struct state_machine *machine) {
    if (machine != NULL) {
        machine->state = STATE_INIT;
    }
}

enum controller_state state_machine_get_state(const struct state_machine *machine) 
{ 
    if (machine ==NULL) {
        return STATE_FAULT; // Return a fault state if the machine pointer is NULL
    }
    return machine->state;
}

enum state_machine_result state_machine_handle_event(struct state_machine *machine, 
    enum controller_event event, 
    bool fault_active) 
{
    if (machine == NULL) {
        return SM_ERROR; // Return an error if the machine pointer is NULL
    }

    if ((machine->state < STATE_INIT) || (machine->state > STATE_FAULT)) {
        return SM_ERROR; // Return an error if the current state is invalid
    }

    if (fault_active) {
        if ((machine->state == STATE_FAULT) && (event == EVENT_RESET_FAULT)) {
            return SM_TRANSITION_DENIED; // Deny transition if already in fault state and reset event is received
        }

        if (machine->state == STATE_FAULT) {
            machine->state = STATE_FAULT; // Transition to fault state on active fault
            return SM_EVENT_IGNORED; // Ignore other events in fault state
        }

        machine->state = STATE_FAULT; // Transition to fault state on active fault
        return SM_TRANSITION_OK; // Indicate that the transition to fault state was successful
    }

    switch (machine->state) {
        case STATE_INIT:
            if (event == EVENT_INIT_COMPLETED) {
                machine->state = STATE_IDLE;
                return SM_TRANSITION_OK;
            }
            return SM_EVENT_IGNORED; // Ignore other events in INIT state
            
            break;

        case STATE_IDLE:
            if (event == EVENT_START) {
                machine->state = STATE_RUNNING;
                return SM_TRANSITION_OK;
            } 
            return SM_EVENT_IGNORED; // Ignore other events in IDLE state
            
            break;

        case STATE_RUNNING:
            if (event == EVENT_STOP) {
                machine->state = STATE_IDLE;
                return SM_TRANSITION_OK;
            }
            return SM_EVENT_IGNORED; // Ignore other events in RUNNING state
            break;

        case STATE_FAULT:
            if (event == EVENT_RESET_FAULT) {
                machine->state = STATE_IDLE; // Reset to idle on fault reset
                return SM_TRANSITION_OK;
            }
            return SM_TRANSITION_DENIED; // Deny other events in FAULT state
            break;

        default:
            machine->state = STATE_FAULT; // Transition to fault state on unknown state
            return SM_ERROR; // Unknown state
    }

    
}