#include "audio_adapter.h"
int audio_clock_start(AudioClock *clock, int64_t start_tick, int64_t tick_frequency) {
    if (!clock || tick_frequency <= 0) return -1;
    clock->start_tick = start_tick;
    clock->tick_frequency = tick_frequency;
    clock->chart_offset_ms = 0;
    return 0;
}
int32_t audio_clock_time_ms(const AudioClock *clock, int64_t current_tick) {
    if (!clock || clock->tick_frequency <= 0) return 0;
    int64_t elapsed = current_tick - clock->start_tick;
    return (int32_t)(elapsed * 1000 / clock->tick_frequency);
}
