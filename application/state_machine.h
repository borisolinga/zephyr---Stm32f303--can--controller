#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <stdbool.h>

enum controller_state {
    STATE_INIT,
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FAULT
};

enum controller_event {
    EVENT_INIT_COMPLETED,
    EVENT_START,
    EVENT_STOP, 
    EVENT_RESET_FAULT,
    EVENT_FAULT_DETECTED
};

enum state_machine_result {
    SM_TRANSITION_OK,
    SM_EVENT_IGNORED,
    SM_TRANSITION_DENIED,
    SM_ERROR
};

struct state_machine{
    enum controller_state state;
};

void state_machine_init(struct state_machine *machine);


enum controller_state state_machine_get_state(const struct state_machine *machine); // Get the current state of the state machine

enum state_machine_result state_machine_handle_event(struct state_machine *machine, 
    enum controller_event event, 
    bool fault_active); // Handle an event and transition states if valid

#endif