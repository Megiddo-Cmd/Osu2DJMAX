# Osu2DJMAX PRX

PC and PSP implementation project for converting osu!mania `.osz` beatmaps into an
explicit, portable chart format for a legally owned DJMAX Portable Clazziquai Edition
environment.

## Status

- Implemented and PC-tested: `.osu` parsing, 4K-8K conversion, lane mapping,
  chart writer/reader, OSZ ZIP extraction, PC converter executable.
- Interface-only/unverified: PSP UI, PRX loading, audio playback, video decoding.
- Mock only: DJMAX native engine adapter.
- Not included: DJMAX executables, game resources, memory addresses, or offsets.

## Build

```sh
make test
make chart_converter
./chart_converter beatmap.osu chart.bin
./chart_converter beatmap.osz chart.bin cache-directory
make psp
```

`make psp` requires PSPDEV/PSPSDK. Native DJMAX integration is not complete until
verified on the target engine.