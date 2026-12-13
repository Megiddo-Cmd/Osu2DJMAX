#include "osu_parser.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim(char *text) {
    char *start = text;
    char *end;
    while (*start && isspace((unsigned char)*start)) ++start;
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) --end;
    memmove(text, start, (size_t)(end - start));
    text[end - start] = '\0';
}

static char *copy_segment(const char *text) {
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy) memcpy(copy, text, length + 1);
    return copy;
}

static void copy_field(char *dst, size_t size, const char *src) {
    snprintf(dst, size, "%s", src);
}

int osu_parser_parse_memory(const char *data, size_t size, OsuBeatmap *beatmap) {
    char *text, *line;
    char section[32] = "";
    int mode_seen = 0;
    if (!data || !beatmap || size == 0) return -1;
    text = (char *)malloc(size + 1);
    if (!text) return -2;
    memcpy(text, data, size);
    text[size] = '\0';
    memset(beatmap, 0, sizeof(*beatmap));
    beatmap->mode = -1;

    line = text;
    while (*line) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = '\0';
        trim(line);
        if (line[0] == '[') {
            char *close = strchr(line, ']');
            if (close) {
                *close = '\0';
                snprintf(section, sizeof(section), "%s", line + 1);
            }
        } else if (line[0] && line[0] != '/' && line[0] != ';') {
            if (strcmp(section, "General") == 0) {
                char *colon = strchr(line, ':');
                if (colon) {
                    char *key = line, *value = colon + 1;
                    *colon = '\0'; trim(key); trim(value);
                    if (strcmp(key, "Mode") == 0) {
                        beatmap->mode = atoi(value);
                        mode_seen = 1;
                    } else if (strcmp(key, "AudioFilename") == 0) {
                        copy_field(beatmap->audio_filename,
                                   sizeof(beatmap->audio_filename), value);
                    }
                }
            } else if (strcmp(section, "Metadata") == 0) {
                char *colon = strchr(line, ':');
                if (colon) {
                    char *key = line, *value = colon + 1;
                    *colon = '\0'; trim(key); trim(value);
                    if (strcmp(key, "Title") == 0)
                        copy_field(beatmap->title, sizeof(beatmap->title), value);
                    else if (strcmp(key, "Artist") == 0)
                        copy_field(beatmap->artist, sizeof(beatmap->artist), value);
                    else if (strcmp(key, "Creator") == 0)
                        copy_field(beatmap->creator, sizeof(beatmap->creator), value);
                    else if (strcmp(key, "Version") == 0)
                        copy_field(beatmap->difficulty, sizeof(beatmap->difficulty), value);
                }
            } else if (strcmp(section, "Difficulty") == 0) {
                char *colon = strchr(line, ':');
                if (colon) {
                    char *key = line, *value = colon + 1;
                    *colon = '\0'; trim(key); trim(value);
                    if (strcmp(key, "CircleSize") == 0)
                        beatmap->circle_size = strtod(value, NULL);
                }
            } else if (strcmp(section, "Events") == 0) {
                if (strncmp(line, "0,", 2) == 0 || strncmp(line, "Video,", 6) == 0 ||
                    strncmp(line, "1,", 2) == 0) {
                    char *copy = copy_segment(line);
                    char *comma1, *comma2, *value;
                    if (!copy) { free(text); return -2; }
                    comma1 = strchr(copy, ',');
                    if (comma1) {
                        comma2 = strchr(comma1 + 1, ',');
                        if (comma2) {
                            *comma1 = '\0';
                            if (strcmp(copy, "Video") == 0 || strcmp(copy, "1") == 0) {
                                value = comma1 + 1;
                                trim(value);
                                beatmap->video_offset_ms = (int32_t)atoi(value);
                                value = comma2 + 1;
                                {
                                    char *comma3 = strchr(value, ',');
                                    if (comma3) *comma3 = '\0';
                                }
                                trim(value);
                                while (*value == '"') ++value;
                                char *end = value + strlen(value);
                                while (end > value &&
                                       (end[-1] == '"' ||
                                        isspace((unsigned char)end[-1]))) --end;
                                *end = '\0';
                                copy_field(beatmap->video_filename,
                                           sizeof(beatmap->video_filename), value);
                            } else if (strcmp(copy, "0") == 0) {
                                value = comma2 + 1;
                                trim(value);
                                while (*value == '"') ++value;
                                char *end = value + strlen(value);
                                while (end > value &&
                                       (end[-1] == '"' ||
                                        isspace((unsigned char)end[-1]))) --end;
                                *end = '\0';
                                copy_field(beatmap->background_filename,
                                           sizeof(beatmap->background_filename), value);
                            }
                        }
                    }
                    free(copy);
                }
            } else if (strcmp(section, "TimingPoints") == 0) {
                char *copy = copy_segment(line);
                char *comma;
                if (!copy) { free(text); return -2; }
                comma = strchr(copy, ',');
                if (comma) {
                    *comma = '\0';
                    double beat_length = strtod(comma + 1, NULL);
                    if (beatmap->timing_count < CHART_MAX_TIMING_POINTS &&
                        beat_length > 0.0) {
                        ChartTimingPoint *point =
                            &beatmap->timing[beatmap->timing_count++];
                        point->offset_ms = (int32_t)atoi(copy);
                        point->beat_length_ms = beat_length;
                    }
                }
                free(copy);
            } else if (strcmp(section, "HitObjects") == 0) {
                char *copy = copy_segment(line);
                char *p, *comma;
                char *fields[6];
                int count = 0;
                if (!copy) { free(text); return -2; }
                p = copy;
                while (count < 6 && p) {
                    fields[count++] = p;
                    comma = strchr(p, ',');
                    if (!comma) break;
                    *comma = '\0';
                    p = comma + 1;
                }
                if (count >= 5 && beatmap->object_count < CHART_MAX_NOTES) {
                    OsuHitObject *object =
                        &beatmap->objects[beatmap->object_count++];
                    object->x = (int32_t)atoi(fields[0]);
                    object->time_ms = (int32_t)atoi(fields[2]);
                    object->type = (uint32_t)atoi(fields[3]);
                    object->end_time_ms = object->time_ms;
                    if ((object->type & 128u) && count >= 6) {
                        char *colon = strchr(fields[5], ':');
                        if (colon) *colon = '\0';
                        object->end_time_ms = (int32_t)atoi(fields[5]);
                    }
                }
                free(copy);
            }
        }
        if (!nl) break;
        line = nl + 1;
    }
    free(text);
    if (!mode_seen) return -3;
    if (beatmap->mode != 3) return -4;
    if (beatmap->circle_size < 4.0 || beatmap->circle_size > 8.0) return -5;
    beatmap->key_count = (int)(beatmap->circle_size + 0.5);
    return 0;
}

int osu_parser_parse_file(const char *path, OsuBeatmap *beatmap) {
    FILE *fp;
    long length;
    char *data;
    int result;
    if (!path || !beatmap) return -1;
    fp = fopen(path, "rb");
    if (!fp) return -2;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return -3; }
    length = ftell(fp);
    if (length <= 0 || length > 64L * 1024L * 1024L) { fclose(fp); return -4; }
    rewind(fp);
    data = (char *)malloc((size_t)length);
    if (!data) { fclose(fp); return -5; }
    if (fread(data, 1, (size_t)length, fp) != (size_t)length) {
        free(data); fclose(fp); return -6;
    }
    fclose(fp);
    result = osu_parser_parse_memory(data, (size_t)length, beatmap);
    free(data);
    return result;
}
