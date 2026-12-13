#ifndef OSU2DJMAX_CONFIG_H
#define OSU2DJMAX_CONFIG_H

typedef struct {
    int auto_key_detect;
    int lane_profile;
    int judgement_offset_ms;
    int use_video;
    int debug_log;
    char cache_location[128];
} Osu2DjmaxConfig;

int config_load(const char *path, Osu2DjmaxConfig *config);
int config_save(const char *path, const Osu2DjmaxConfig *config);
void config_set_defaults(Osu2DjmaxConfig *config);

#endif
