# Testing

PC tests cover 4K parsing, lane mapping, hold length, timing points, chart round-trip,
and rejection of non-mania mode.

Hardware testing has not been performed. PPSSPP and PSP-3000 results must be recorded
separately.

PC conversion of a generated 7K OSZ passed with the current chart reader/writer and
ZIP extraction path. No real PSP or DJMAX native test has been performed.

GitHub Actions builds the PRX using PSPDEV/PSPSDK in the `pspdev/pspdev` container.
That cross-build does not substitute for PPSSPP or physical PSP loading tests.
