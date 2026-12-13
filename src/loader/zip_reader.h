#ifndef OSU2DJMAX_ZIP_READER_H
#define OSU2DJMAX_ZIP_READER_H

#include <stdint.h>
#include <stdio.h>

typedef struct {
    char name[256];
    uint32_t compression;
    uint32_t crc32;
    uint32_t compressed_size;
    uint32_t uncompressed_size;
    uint32_t local_header_offset;
} ZipEntry;

typedef struct {
    FILE *fp;
    ZipEntry *entries;
    uint32_t entry_count;
} ZipArchive;

int zip_reader_open(ZipArchive *archive, const char *path);
void zip_reader_close(ZipArchive *archive);
const ZipEntry *zip_reader_find_extension(ZipArchive *archive, const char *extension);
int zip_reader_extract(ZipArchive *archive, const ZipEntry *entry, const char *output_path);

#endif
