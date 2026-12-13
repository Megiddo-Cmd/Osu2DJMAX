#include "chart_format.h"

#include <stdio.h>
#include <string.h>

static void put_u32_le(FILE *fp, uint32_t value) {
    uint8_t b[4] = {(uint8_t)value, (uint8_t)(value >> 8),
                    (uint8_t)(value >> 16), (uint8_t)(value >> 24)};
    fwrite(b, 1, sizeof(b), fp);
}

static void put_i32_le(FILE *fp, int32_t value) {
    put_u32_le(fp, (uint32_t)value);
}

static void put_text(FILE *fp, const char *text, size_t size) {
    char b[128];
    if (size > sizeof(b)) size = sizeof(b);
    memset(b, 0, sizeof(b));
    if (text) snprintf(b, size, "%s", text);
    fwrite(b, 1, size, fp);
}

int chart_writer_write(const char *path, const Chart *chart) {
    FILE *fp;
    uint32_t i;
    if (!path || !chart) return -1;
    if (chart->timing_count > CHART_MAX_TIMING_POINTS ||
        chart->note_count > CHART_MAX_NOTES) return -2;
    fp = fopen(path, "wb");
    if (!fp) return -3;
    fwrite(CHART_MAGIC, 1, 4, fp);
    put_u32_le(fp, CHART_FORMAT_VERSION);
    put_u32_le(fp, chart->key_count);
    put_i32_le(fp, chart->audio_offset_ms);
    put_i32_le(fp, chart->video_offset_ms);
    put_u32_le(fp, chart->timing_count);
    put_u32_le(fp, chart->note_count);
    put_u32_le(fp, chart->hold_count);
    put_text(fp, chart->title, CHART_TITLE_SIZE);
    put_text(fp, chart->artist, CHART_TITLE_SIZE);
    put_text(fp, chart->creator, CHART_TITLE_SIZE);
    put_text(fp, chart->difficulty, CHART_TITLE_SIZE);
    put_text(fp, chart->audio_filename, CHART_FILENAME_SIZE);
    put_text(fp, chart->video_filename, CHART_FILENAME_SIZE);
    for (i = 0; i < chart->timing_count; ++i) {
        put_i32_le(fp, chart->timing[i].offset_ms);
        put_u32_le(fp, (uint32_t)(chart->timing[i].beat_length_ms * 1000.0));
    }
    for (i = 0; i < chart->note_count; ++i) {
        put_i32_le(fp, chart->notes[i].time_ms);
        put_u32_le(fp, chart->notes[i].lane);
        put_u32_le(fp, chart->notes[i].is_hold ? 1u : 0u);
        put_i32_le(fp, chart->notes[i].end_time_ms);
    }
    if (ferror(fp)) {
        fclose(fp);
        return -4;
    }
    fclose(fp);
    return 0;
}
