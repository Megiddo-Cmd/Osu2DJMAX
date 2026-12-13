#include "video_adapter.h"

static VideoStatus status = VIDEO_STATUS_UNAVAILABLE;

VideoStatus video_adapter_status(void) { return status; }
int video_adapter_open(const Chart *chart) {
    if (!chart || !chart->video_filename[0]) {
        status = VIDEO_STATUS_UNAVAILABLE;
        return -1;
    }
    status = VIDEO_STATUS_UNAVAILABLE;
    return -2;
}
void video_adapter_close(void) { status = VIDEO_STATUS_UNAVAILABLE; }
