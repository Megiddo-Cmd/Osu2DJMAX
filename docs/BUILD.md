# Build

## PC

Requirements: C11 compiler, make, zlib headers and library.

```sh
make test
make chart_converter
```

## PSP

Install PSPDEV/PSPSDK and source its environment. Then run `make psp`. The target
builds `Osu2DJMAX.prx` with firmware target 6.61 and checks that the artifact exists.
The Makefile prints an error when `psp-config` is unavailable.

GitHub Actions uses the `pspdev/pspdev` container for PRX build verification and
attaches `Osu2DJMAX.prx` to tagged preview releases. This is a bootstrap PRX, not a
completed game plugin. EBOOT packaging is intentionally not produced.
