#ifndef OSU2DJMAX_CHART_FORMAT_H
#define OSU2DJMAX_CHART_FORMAT_H

#include <stddef.h>
#include <stdint.h>

#define CHART_FORMAT_VERSION 1u
#define CHART_MAGIC "O2D1"
#define CHART_TITLE_SIZE 128u
#define CHART_FILENAME_SIZE 128u
#define CHART_MAX_TIMING_POINTS 4096u
#define CHART_MAX_NOTES 32768u

typedef struct {
    int32_t offset_ms;
    double beat_length_ms;
} ChartTimingPoint;

typedef struct {
    int32_t time_ms;
    uint8_t lane;
    uint8_t is_hold;
    uint16_t reserved;
    int32_t end_time_ms;
} ChartNote;

typedef struct {
    char title[CHART_TITLE_SIZE];
    char artist[CHART_TITLE_SIZE];
    char creator[CHART_TITLE_SIZE];
    char difficulty[CHART_TITLE_SIZE];
    char audio_filename[CHART_FILENAME_SIZE];
    char video_filename[CHART_FILENAME_SIZE];
    uint32_t key_count;
    int32_t audio_offset_ms;
    int32_t video_offset_ms;
    uint32_t timing_count;
    uint32_t note_count;
    uint32_t hold_count;
    ChartTimingPoint timing[CHART_MAX_TIMING_POINTS];
    ChartNote notes[CHART_MAX_NOTES];
} Chart;

int chart_writer_write(const char *path, const Chart *chart);
int chart_reader_read(const char *path, Chart *chart);

#endif
