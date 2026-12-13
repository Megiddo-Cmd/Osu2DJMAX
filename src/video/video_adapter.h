#ifndef OSU2DJMAX_VIDEO_ADAPTER_H
#define OSU2DJMAX_VIDEO_ADAPTER_H
#include "../chart/chart_format.h"

typedef enum {
    VIDEO_STATUS_UNAVAILABLE = 0,
    VIDEO_STATUS_READY,
    VIDEO_STATUS_PLAYING,
    VIDEO_STATUS_PAUSED,
    VIDEO_STATUS_ENDED
} VideoStatus;

VideoStatus video_adapter_status(void);
int video_adapter_open(const Chart *chart);
void video_adapter_close(void);

#endif
