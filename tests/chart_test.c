#include "../src/parser/osu_parser.h"
#include "../src/converter/chart_converter.h"
#include "../src/chart/chart_format.h"

#include <stdio.h>
#include <string.h>

static const char valid_4k[] =
"osu file format v14\n\n"
"[General]\nMode: 3\nAudioFilename: audio.mp3\n\n"
"[Metadata]\nTitle:Test Song\nArtist:Test Artist\nCreator:Mapper\nVersion:Normal\n\n"
"[Difficulty]\nCircleSize:4\n\n"
"[Events]\n0,0,\"bg.jpg\",0,0\nVideo,1000,\"video.mp4\",0,0\n\n"
"[TimingPoints]\n0,500.000,4,1,0,100,1,0\n1000,250.000,4,1,0,100,1,0\n\n"
"[HitObjects]\n64,192,100,1,0,0:0:0:0:\n192,192,200,1,0,0:0:0:0:\n320,192,300,128,0,800:0:0:0:0:\n448,192,400,1,0,0:0:0:0:\n";

static int test_parser_and_converter(void) {
    OsuBeatmap beatmap;
    Chart chart;
    if (osu_parser_parse_memory(valid_4k, sizeof(valid_4k) - 1, &beatmap) != 0)
        return 1;
    if (beatmap.mode != 3 || beatmap.key_count != 4)
        return 2;
    if (beatmap.object_count != 4 || beatmap.timing_count != 2)
        return 3;
    if (strcmp(beatmap.video_filename, "video.mp4") != 0)
        return 31;
    if (chart_converter_convert(&beatmap, &chart) != 0)
        return 4;
    if (chart.key_count != 4 || chart.note_count != 4 || chart.hold_count != 1)
        return 5;
    if (chart.notes[0].lane != 0 || chart.notes[1].lane != 1 ||
        chart.notes[2].lane != 2 || chart.notes[3].lane != 3)
        return 6;
    if (chart.notes[2].end_time_ms != 800)
        return 7;
    if (chart_writer_write("chart_test.bin", &chart) != 0)
        return 8;
    memset(&chart, 0, sizeof(chart));
    if (chart_reader_read("chart_test.bin", &chart) != 0)
        return 9;
    if (chart.key_count != 4 || chart.note_count != 4 ||
        chart.hold_count != 1)
        return 10;
    remove("chart_test.bin");
    return 0;
}

static int test_rejects_other_modes(void) {
    OsuBeatmap beatmap;
    const char mode2[] =
        "[General]\nMode: 2\nAudioFilename:a.mp3\n"
        "[Difficulty]\nCircleSize:4\n";
    if (osu_parser_parse_memory(mode2, sizeof(mode2) - 1, &beatmap) != -4)
        return 1;
    return 0;
}

static int test_7k_lane_mapping(void) {
    const char beatmap_7k[] =
        "[General]\nMode: 3\nAudioFilename:a.mp3\n"
        "[Difficulty]\nCircleSize:7\n"
        "[HitObjects]\n0,192,100,1,0\n73,192,200,1,0\n"
        "146,192,300,1,0\n219,192,400,1,0\n"
        "292,192,500,1,0\n365,192,600,1,0\n"
        "511,192,700,1,0\n";
    OsuBeatmap beatmap;
    Chart chart;
    if (osu_parser_parse_memory(beatmap_7k, sizeof(beatmap_7k) - 1, &beatmap) != 0)
        return 1;
    if (beatmap.key_count != 7 || chart_converter_convert(&beatmap, &chart) != 0)
        return 2;
    if (chart.notes[0].lane != 0 || chart.notes[6].lane != 6)
        return 3;
    return 0;
}

int main(void) {
    int result = test_parser_and_converter();
    if (result != 0) {
        fprintf(stderr, "parser/converter test failed: %d\n", result);
        return 1;
    }
    result = test_rejects_other_modes();
    if (result != 0) {
        fprintf(stderr, "mode rejection test failed: %d\n", result);
        return 1;
    }
    result = test_7k_lane_mapping();
    if (result != 0) {
        fprintf(stderr, "7K lane mapping test failed: %d\n", result);
        return 1;
    }
    puts("chart_test: PASS");
    return 0;
}
