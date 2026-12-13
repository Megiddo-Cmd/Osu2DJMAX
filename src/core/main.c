#include "lifecycle.h"
#ifdef PSP
#include <pspkernel.h>
PSP_MODULE_INFO("Osu2DJMAX", PSP_MODULE_USER, 1, 0);
PSP_HEAP_SIZE_KB(-1024);
int module_start(SceSize args, void *argp) {
    (void)args; (void)argp;
    return lifecycle_init() == 0 ? 0 : 1;
}
int module_stop(SceSize args, void *argp) {
    (void)args; (void)argp;
    lifecycle_shutdown();
    return 0;
}
#else
int main(void) {
    return lifecycle_init() == 0 ? 0 : 1;
}
#endif
