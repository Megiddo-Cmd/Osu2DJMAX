#ifndef OSU2DJMAX_OSU_PARSER_H
#define OSU2DJMAX_OSU_PARSER_H

#include <stddef.h>
#include "../chart/chart_format.h"

typedef struct {
    int32_t time_ms;
    int32_t end_time_ms;
    int32_t x;
    uint32_t type;
} OsuHitObject;

typedef struct {
    char title[CHART_TITLE_SIZE];
    char artist[CHART_TITLE_SIZE];
    char creator[CHART_TITLE_SIZE];
    char difficulty[CHART_TITLE_SIZE];
    char audio_filename[CHART_FILENAME_SIZE];
    char background_filename[CHART_FILENAME_SIZE];
    char video_filename[CHART_FILENAME_SIZE];
    int32_t video_offset_ms;
    int mode;
    int key_count;
    double circle_size;
    ChartTimingPoint timing[CHART_MAX_TIMING_POINTS];
    uint32_t timing_count;
    OsuHitObject objects[CHART_MAX_NOTES];
    uint32_t object_count;
} OsuBeatmap;

int osu_parser_parse_file(const char *path, OsuBeatmap *beatmap);
int osu_parser_parse_memory(const char *data, size_t size, OsuBeatmap *beatmap);

#endif
