#include "chart_format.h"

#include <stdio.h>
#include <string.h>

static int get_u32_le(FILE *fp, uint32_t *value) {
    uint8_t b[4];
    if (fread(b, 1, 4, fp) != 4) return -1;
    *value = (uint32_t)b[0] | ((uint32_t)b[1] << 8)
           | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return 0;
}

static int get_i32_le(FILE *fp, int32_t *value) {
    uint32_t raw;
    if (get_u32_le(fp, &raw) != 0) return -1;
    *value = (int32_t)raw;
    return 0;
}

static int get_text(FILE *fp, char *text, size_t size) {
    if (fread(text, 1, size, fp) != size) return -1;
    text[size - 1] = '\0';
    return 0;
}

int chart_reader_read(const char *path, Chart *chart) {
    FILE *fp;
    char magic[4];
    uint32_t version, i, raw;
    if (!path || !chart) return -1;
    memset(chart, 0, sizeof(*chart));
    fp = fopen(path, "rb");
    if (!fp) return -2;
    if (fread(magic, 1, 4, fp) != 4 || memcmp(magic, CHART_MAGIC, 4) != 0) goto fail;
    if (get_u32_le(fp, &version) != 0 || version != CHART_FORMAT_VERSION) goto fail;
    if (get_u32_le(fp, &chart->key_count) != 0 ||
        get_i32_le(fp, &chart->audio_offset_ms) != 0 ||
        get_i32_le(fp, &chart->video_offset_ms) != 0 ||
        get_u32_le(fp, &chart->timing_count) != 0 ||
        get_u32_le(fp, &chart->note_count) != 0 ||
        get_u32_le(fp, &chart->hold_count) != 0) goto fail;
    if (chart->timing_count > CHART_MAX_TIMING_POINTS ||
        chart->note_count > CHART_MAX_NOTES ||
        chart->key_count < 4 || chart->key_count > 8) goto fail;
    if (get_text(fp, chart->title, CHART_TITLE_SIZE) != 0 ||
        get_text(fp, chart->artist, CHART_TITLE_SIZE) != 0 ||
        get_text(fp, chart->creator, CHART_TITLE_SIZE) != 0 ||
        get_text(fp, chart->difficulty, CHART_TITLE_SIZE) != 0 ||
        get_text(fp, chart->audio_filename, CHART_FILENAME_SIZE) != 0 ||
        get_text(fp, chart->video_filename, CHART_FILENAME_SIZE) != 0) goto fail;
    for (i = 0; i < chart->timing_count; ++i) {
        if (get_i32_le(fp, &chart->timing[i].offset_ms) != 0 ||
            get_u32_le(fp, &raw) != 0) goto fail;
        chart->timing[i].beat_length_ms = (double)raw / 1000.0;
    }
    for (i = 0; i < chart->note_count; ++i) {
        uint32_t lane, hold;
        if (get_i32_le(fp, &chart->notes[i].time_ms) != 0 ||
            get_u32_le(fp, &lane) != 0 ||
            get_u32_le(fp, &hold) != 0 ||
            get_i32_le(fp, &chart->notes[i].end_time_ms) != 0) goto fail;
        if (lane >= chart->key_count) goto fail;
        chart->notes[i].lane = (uint8_t)lane;
        chart->notes[i].is_hold = hold ? 1 : 0;
    }
    fclose(fp);
    return 0;
fail:
    fclose(fp);
    return -3;
}
