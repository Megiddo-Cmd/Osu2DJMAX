#ifndef OSU2DJMAX_AUDIO_ADAPTER_H
#define OSU2DJMAX_AUDIO_ADAPTER_H
#include <stdint.h>
typedef struct {
    int64_t start_tick;
    int64_t tick_frequency;
    int32_t chart_offset_ms;
} AudioClock;
int audio_clock_start(AudioClock *clock, int64_t start_tick, int64_t tick_frequency);
int32_t audio_clock_time_ms(const AudioClock *clock, int64_t current_tick);
#endif
