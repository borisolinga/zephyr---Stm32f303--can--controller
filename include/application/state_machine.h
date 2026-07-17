#ifndef APPLICATION_STATE_MACHINE_H_
#define APPLICATION_STATE_MACHINE_H_

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

enum controller_state {
    STATE_INIT = 0,
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FAULT,
};

enum controller_event {
    EVENT_INIT_DONE = 0,
    EVENT_START,
    EVENT_STOP,
    EVENT_FAULT_DETECTED,
    EVENT_RESET_FAULT,
};

enum controller_state state_machine_next(enum controller_state current,
                                         enum controller_event event,
                                         bool fault_active);

#ifdef __cplusplus
}
#endif

#endif
