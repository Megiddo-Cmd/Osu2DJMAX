#include "../src/loader/osz_loader.h"
#include "../src/parser/osu_parser.h"
#include "../src/converter/chart_converter.h"
#include "../src/chart/chart_format.h"

#include <stdio.h>
#include <string.h>

static void usage(const char *name) {
    fprintf(stderr, "Usage: %s <beatmap.osz|beatmap.osu> <output.chart.bin> [extract-dir]\n", name);
}

int main(int argc, char **argv) {
    const char *input, *output, *extract_dir = "/tmp/osu2djmax";
    OsuBeatmap beatmap;
    Chart chart;
    int result;
    if (argc < 3) { usage(argv[0]); return 2; }
    input = argv[1];
    output = argv[2];
    if (argc >= 4) extract_dir = argv[3];
    if (strstr(input, ".osz") || strstr(input, ".OSZ")) {
        OszLoader loader;
        result = osz_loader_open(&loader, input, extract_dir);
        if (result != 0) {
            fprintf(stderr, "OSZ load failed: %d\n", result);
            return 1;
        }
        result = osu_parser_parse_file(osz_loader_osu_path(&loader), &beatmap);
        osz_loader_close(&loader);
    } else {
        result = osu_parser_parse_file(input, &beatmap);
    }
    if (result != 0) {
        fprintf(stderr, "osu! parser failed: %d\n", result);
        return 1;
    }
    if (chart_converter_convert(&beatmap, &chart) != 0) {
        fprintf(stderr, "chart conversion failed\n");
        return 1;
    }
    if (chart_writer_write(output, &chart) != 0) {
        fprintf(stderr, "chart write failed\n");
        return 1;
    }
    printf("Converted %s: %uK, %u notes, %u holds, %u timing points\n",
           beatmap.difficulty, chart.key_count, chart.note_count,
           chart.hold_count, chart.timing_count);
    printf("Audio: %s\n", chart.audio_filename);
    printf("Video: %s\n", chart.video_filename[0] ? chart.video_filename : "(none)");
    return 0;
}
