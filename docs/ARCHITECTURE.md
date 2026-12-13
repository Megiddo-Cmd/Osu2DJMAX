# Architecture

Pipeline:

OSZ -> ZIP/OSU parser -> osu!mania beatmap -> chart converter -> chart.bin

DJMAX native integration is isolated behind `DjmaxAdapter`. The shipped adapter is
mock-only. Video support is unavailable until a PSP-supported codec and verified
Media Engine or `sceMpeg` API usage are established.
