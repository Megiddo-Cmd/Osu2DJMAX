#include "video_sync.h"
int32_t video_sync_position_ms(int32_t chart_time_ms, int32_t video_offset_ms) {
    return chart_time_ms - video_offset_ms;
}
