#include "chart_converter.h"

#include <stdio.h>
#include <string.h>

int chart_converter_convert(const OsuBeatmap *beatmap, Chart *chart) {
    uint32_t i;
    if (!beatmap || !chart) return -1;
    if (beatmap->mode != 3) return -2;
    if (beatmap->key_count < 4 || beatmap->key_count > 8) return -3;
    if (beatmap->timing_count > CHART_MAX_TIMING_POINTS ||
        beatmap->object_count > CHART_MAX_NOTES) return -4;
    memset(chart, 0, sizeof(*chart));
    snprintf(chart->title, sizeof(chart->title), "%s", beatmap->title);
    snprintf(chart->artist, sizeof(chart->artist), "%s", beatmap->artist);
    snprintf(chart->creator, sizeof(chart->creator), "%s", beatmap->creator);
    snprintf(chart->difficulty, sizeof(chart->difficulty), "%s", beatmap->difficulty);
    snprintf(chart->audio_filename, sizeof(chart->audio_filename),
             "%s", beatmap->audio_filename);
    snprintf(chart->video_filename, sizeof(chart->video_filename),
             "%s", beatmap->video_filename);
    chart->key_count = (uint32_t)beatmap->key_count;
    chart->video_offset_ms = beatmap->video_offset_ms;
    chart->timing_count = beatmap->timing_count;
    memcpy(chart->timing, beatmap->timing,
           beatmap->timing_count * sizeof(ChartTimingPoint));
    chart->note_count = beatmap->object_count;
    chart->hold_count = 0;
    for (i = 0; i < beatmap->object_count; ++i) {
        const OsuHitObject *source = &beatmap->objects[i];
        ChartNote *note = &chart->notes[i];
        int lane = source->x * beatmap->key_count / 512;
        if (lane < 0) lane = 0;
        if (lane >= beatmap->key_count) lane = beatmap->key_count - 1;
        note->lane = (uint8_t)lane;
        note->time_ms = source->time_ms;
        note->end_time_ms = source->end_time_ms;
        note->is_hold = (source->type & 128u) ? 1 : 0;
        if (note->is_hold) ++chart->hold_count;
    }
    return 0;
}
