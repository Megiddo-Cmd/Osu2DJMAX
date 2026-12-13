#include "config.h"

#include <stdio.h>
#include <string.h>

void config_set_defaults(Osu2DjmaxConfig *config) {
    if (!config) return;
    memset(config, 0, sizeof(*config));
    config->auto_key_detect = 1;
    config->lane_profile = 0;
    config->use_video = 1;
    snprintf(config->cache_location, sizeof(config->cache_location),
             "ms0:/PSP/GAME/Osu2DJMAX/cache");
}

int config_load(const char *path, Osu2DjmaxConfig *config) {
    FILE *fp;
    char line[256];
    char key[128], value[128];
    if (!path || !config) return -1;
    config_set_defaults(config);
    fp = fopen(path, "r");
    if (!fp) return -2;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, " %127[^=]=%127s", key, value) == 2) {
            if (strcmp(key, "auto_key_detect") == 0)
                config->auto_key_detect = atoi(value);
            else if (strcmp(key, "lane_profile") == 0)
                config->lane_profile = atoi(value);
            else if (strcmp(key, "judgement_offset_ms") == 0)
                config->judgement_offset_ms = atoi(value);
            else if (strcmp(key, "use_video") == 0)
                config->use_video = atoi(value);
            else if (strcmp(key, "debug_log") == 0)
                config->debug_log = atoi(value);
            else if (strcmp(key, "cache_location") == 0)
                snprintf(config->cache_location, sizeof(config->cache_location),
                         "%s", value);
        }
    }
    fclose(fp);
    return 0;
}

int config_save(const char *path, const Osu2DjmaxConfig *config) {
    FILE *fp;
    if (!path || !config) return -1;
    fp = fopen(path, "w");
    if (!fp) return -2;
    fprintf(fp, "auto_key_detect=%d\n", config->auto_key_detect);
    fprintf(fp, "lane_profile=%d\n", config->lane_profile);
    fprintf(fp, "judgement_offset_ms=%d\n", config->judgement_offset_ms);
    fprintf(fp, "use_video=%d\n", config->use_video);
    fprintf(fp, "debug_log=%d\n", config->debug_log);
    fprintf(fp, "cache_location=%s\n", config->cache_location);
    fclose(fp);
    return 0;
}
