#ifndef OSU2DJMAX_DJMAX_ADAPTER_H
#define OSU2DJMAX_DJMAX_ADAPTER_H
#include <stdint.h>
#include "../chart/chart_format.h"

typedef struct {
    int (*start)(const Chart *chart);
    void (*stop)(void);
    void (*update)(int32_t audio_time_ms);
} DjmaxAdapter;

const DjmaxAdapter *djmax_adapter_mock(void);
#endif
