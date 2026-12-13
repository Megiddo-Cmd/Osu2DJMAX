#include "osz_loader.h"

#include <stdio.h>
#include <string.h>
#include "file_manager.h"

int osz_loader_open(OszLoader *loader, const char *osz_path, const char *extract_dir) {
    const ZipEntry *osu;
    char output[512];
    if (!loader || !osz_path || !extract_dir) return -1;
    memset(loader, 0, sizeof(*loader));
    if (zip_reader_open(&loader->archive, osz_path) != 0) return -2;
    if (file_manager_mkdir_p(extract_dir) != 0) {
        zip_reader_close(&loader->archive); return -3;
    }
    osu = zip_reader_find_extension(&loader->archive, ".osu");
    if (!osu) {
        zip_reader_close(&loader->archive); return -4;
    }
    snprintf(output, sizeof(output), "%s/chart.osu", extract_dir);
    if (zip_reader_extract(&loader->archive, osu, output) != 0) {
        zip_reader_close(&loader->archive); return -5;
    }
    snprintf(loader->osu_path, sizeof(loader->osu_path), "%s", output);
    return 0;
}

void osz_loader_close(OszLoader *loader) {
    if (!loader) return;
    zip_reader_close(&loader->archive);
    loader->osu_path[0] = '\0';
}

const char *osz_loader_osu_path(const OszLoader *loader) {
    return loader ? loader->osu_path : NULL;
}
