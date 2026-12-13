# Build

## PC

Requirements: C11 compiler, make, zlib headers and library.

```sh
make test
make chart_converter
```

## PSP

Install PSPDEV/PSPSDK and source its environment. Then run `make psp`. The Makefile
prints an error when `psp-config` is unavailable.

PSP EBOOT packaging and PRX loading remain separate, verified installation steps.
