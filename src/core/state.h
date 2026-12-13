#ifndef OSU2DJMAX_STATE_H
#define OSU2DJMAX_STATE_H

typedef enum {
    O2D_STATE_UNINITIALIZED = 0,
    O2D_STATE_IDLE,
    O2D_STATE_READY,
    O2D_STATE_ERROR,
    O2D_STATE_STOPPED
} O2dState;

O2dState state_get(void);
void state_set(O2dState state);
const char *state_name(O2dState state);

#endif
