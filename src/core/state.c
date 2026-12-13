#include "state.h"

static O2dState current_state = O2D_STATE_UNINITIALIZED;
O2dState state_get(void) { return current_state; }
void state_set(O2dState state) { current_state = state; }
const char *state_name(O2dState state) {
    switch (state) {
    case O2D_STATE_IDLE: return "idle";
    case O2D_STATE_READY: return "ready";
    case O2D_STATE_ERROR: return "error";
    case O2D_STATE_STOPPED: return "stopped";
    default: return "uninitialized";
    }
}
