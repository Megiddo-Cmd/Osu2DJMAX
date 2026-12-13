#ifndef OSU2DJMAX_CHART_CONVERTER_H
#define OSU2DJMAX_CHART_CONVERTER_H

#include "../chart/chart_format.h"
#include "../parser/osu_parser.h"

int chart_converter_convert(const OsuBeatmap *beatmap, Chart *chart);

#endif
