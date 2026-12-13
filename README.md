# Osu2DJMAX PRX

PC and PSP implementation project for converting osu!mania `.osz` beatmaps into an
explicit, portable chart format for a legally owned DJMAX Portable Clazziquai Edition
environment.

## Status

- Implemented and PC-tested: `.osu` parsing, 4K-8K conversion, lane mapping,
  chart writer/reader, OSZ ZIP extraction, PC converter executable.
- PSPDEV build target: `make psp` creates `Osu2DJMAX.prx`; GitHub Actions builds
  and attaches that PRX to tagged preview releases.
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

`make psp` requires PSPDEV/PSPSDK. The PRX is currently a loadable bootstrap scaffold;
it does not yet load charts into DJMAX. Native engine integration, installation,
video playback, and real-device operation are not complete until verified.