#include "lifecycle.h"
#include "state.h"
int lifecycle_init(void) { state_set(O2D_STATE_IDLE); return 0; }
void lifecycle_shutdown(void) { state_set(O2D_STATE_STOPPED); }
