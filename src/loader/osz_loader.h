#ifndef OSU2DJMAX_OSZ_LOADER_H
#define OSU2DJMAX_OSZ_LOADER_H

#include "zip_reader.h"

typedef struct {
    ZipArchive archive;
    char osu_path[512];
} OszLoader;

int osz_loader_open(OszLoader *loader, const char *osz_path, const char *extract_dir);
void osz_loader_close(OszLoader *loader);
const char *osz_loader_osu_path(const OszLoader *loader);

#endif
