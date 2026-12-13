#include "zip_reader.h"

#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <zlib.h>

static uint16_t read_u16le(FILE *fp, long offset) {
    uint8_t b[2];
    fseek(fp, offset, SEEK_SET);
    if (fread(b, 1, 2, fp) != 2) return 0;
    return (uint16_t)b[0] | ((uint16_t)b[1] << 8);
}

static uint32_t read_u32le(FILE *fp, long offset) {
    uint8_t b[4];
    fseek(fp, offset, SEEK_SET);
    if (fread(b, 1, 4, fp) != 4) return 0;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8)
         | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static int safe_relative_path(const char *name) {
    if (!name || name[0] == '/' || name[0] == '\\') return 0;
    if (strstr(name, "../") || strstr(name, "..\\") || strstr(name, "/./")) return 0;
    return 1;
}

int zip_reader_open(ZipArchive *archive, const char *path) {
    long size, eocd = -1, p;
    char sig[4];
    uint32_t count, offset;
    if (!archive || !path) return -1;
    memset(archive, 0, sizeof(*archive));
    archive->fp = fopen(path, "rb");
    if (!archive->fp) return -2;
    fseek(archive->fp, 0, SEEK_END);
    size = ftell(archive->fp);
    if (size < 22) goto fail;
    for (p = size - 22; p >= 0 && p >= size - 65557; --p) {
        fseek(archive->fp, p, SEEK_SET);
        if (fread(sig, 1, 4, archive->fp) == 4 &&
            memcmp(sig, "\x50\x4b\x05\x06", 4) == 0) {
            eocd = p;
            break;
        }
    }
    if (eocd < 0) goto fail;
    count = read_u16le(archive->fp, eocd + 10);
    offset = read_u32le(archive->fp, eocd + 16);
    if (!count || count > 4096) goto fail;
    archive->entries = (ZipEntry *)calloc(count, sizeof(ZipEntry));
    if (!archive->entries) goto fail;
    for (uint32_t i = 0; i < count; ++i) {
        uint16_t name_len, extra_len, comment_len;
        ZipEntry *entry = &archive->entries[i];
        fseek(archive->fp, (long)offset, SEEK_SET);
        if (fread(sig, 1, 4, archive->fp) != 4 ||
            memcmp(sig, "\x50\x4b\x01\x02", 4) != 0) goto entries_fail;
        entry->compression = read_u16le(archive->fp, (long)offset + 10);
        entry->crc32 = read_u32le(archive->fp, (long)offset + 16);
        entry->compressed_size = read_u32le(archive->fp, (long)offset + 20);
        entry->uncompressed_size = read_u32le(archive->fp, (long)offset + 24);
        name_len = read_u16le(archive->fp, (long)offset + 28);
        extra_len = read_u16le(archive->fp, (long)offset + 30);
        comment_len = read_u16le(archive->fp, (long)offset + 32);
        entry->local_header_offset = read_u32le(archive->fp, (long)offset + 42);
        if (!name_len || name_len >= sizeof(entry->name)) goto entries_fail;
        fseek(archive->fp, (long)offset + 46, SEEK_SET);
        if (fread(entry->name, 1, name_len, archive->fp) != name_len) goto entries_fail;
        entry->name[name_len] = '\0';
        if (!safe_relative_path(entry->name)) goto entries_fail;
        offset += 46u + name_len + extra_len + comment_len;
    }
    archive->entry_count = count;
    return 0;
entries_fail:
    free(archive->entries);
    archive->entries = NULL;
fail:
    fclose(archive->fp);
    archive->fp = NULL;
    return -3;
}

void zip_reader_close(ZipArchive *archive) {
    if (!archive) return;
    if (archive->fp) fclose(archive->fp);
    free(archive->entries);
    memset(archive, 0, sizeof(*archive));
}

const ZipEntry *zip_reader_find_extension(ZipArchive *archive, const char *extension) {
    if (!archive || !extension) return NULL;
    for (uint32_t i = 0; i < archive->entry_count; ++i) {
        size_t n = strlen(archive->entries[i].name);
        size_t e = strlen(extension);
        if (n >= e && strcasecmp(archive->entries[i].name + n - e, extension) == 0)
            return &archive->entries[i];
    }
    return NULL;
}

int zip_reader_extract(ZipArchive *archive, const ZipEntry *entry, const char *output_path) {
    FILE *out;
    uint16_t name_len, extra_len;
    uint32_t method;
    char sig[4];
    long local;
    if (!archive || !archive->fp || !entry || !output_path) return -1;
    local = entry->local_header_offset;
    fseek(archive->fp, local, SEEK_SET);
    if (fread(sig, 1, 4, archive->fp) != 4 ||
        memcmp(sig, "\x50\x4b\x03\x04", 4) != 0) return -2;
    method = read_u16le(archive->fp, local + 8);
    name_len = read_u16le(archive->fp, local + 26);
    extra_len = read_u16le(archive->fp, local + 28);
    out = fopen(output_path, "wb");
    if (!out) return -3;
    fseek(archive->fp, local + 30 + name_len + extra_len, SEEK_SET);
    if (method == 0) {
        uint8_t b[4096];
        uint32_t remaining = entry->compressed_size;
        while (remaining) {
            size_t chunk = remaining < sizeof(b) ? remaining : sizeof(b);
            if (fread(b, 1, chunk, archive->fp) != chunk) goto fail;
            if (fwrite(b, 1, chunk, out) != chunk) goto fail;
            remaining -= (uint32_t)chunk;
        }
    } else if (method == 8) {
        uint8_t *input = (uint8_t *)malloc(entry->compressed_size);
        uint8_t *output = (uint8_t *)malloc(entry->uncompressed_size);
        z_stream stream;
        int result;
        if (!input || !output) { free(input); free(output); goto fail; }
        if (fread(input, 1, entry->compressed_size, archive->fp) !=
            entry->compressed_size) { free(input); free(output); goto fail; }
        memset(&stream, 0, sizeof(stream));
        stream.next_in = input;
        stream.avail_in = (uInt)entry->compressed_size;
        stream.next_out = output;
        stream.avail_out = (uInt)entry->uncompressed_size;
        result = inflateInit2(&stream, -MAX_WBITS);
        if (result == Z_OK) {
            result = inflate(&stream, Z_FINISH);
            if (result == Z_STREAM_END && stream.total_out == entry->uncompressed_size)
                fwrite(output, 1, entry->uncompressed_size, out);
            else result = Z_DATA_ERROR;
            inflateEnd(&stream);
        }
        free(input);
        free(output);
        if (result != Z_STREAM_END) goto fail;
    } else {
        goto fail;
    }
    fclose(out);
    return 0;
fail:
    fclose(out);
    remove(output_path);
    return -4;
}
