# Chart Format

`chart.bin` format version 1 uses little-endian integers.

Header:

1. `O2D1` magic
2. format version
3. key count
4. audio offset in milliseconds
5. video offset in milliseconds
6. timing-point count
7. note count
8. hold count
9. title, artist, creator, difficulty: 128 bytes each
10. audio and video filenames: 128 bytes each

Each timing point contains signed offset milliseconds and beat length milliseconds
encoded to three decimal places.

Each note contains signed time, unsigned lane, unsigned hold flag, and signed end time.
