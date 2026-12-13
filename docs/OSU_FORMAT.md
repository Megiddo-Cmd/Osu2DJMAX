# osu! Format Support

The parser validates `Mode: 3`, reads `CircleSize`, metadata, audio filename,
video/background events, timing points, and hit objects.

Lane mapping is `floor(x * key_count / 512)`. Hold objects use osu! type 128 and
end time from the beginning of the hold end field.

Storyboard, slider gameplay, and non-mania mode data are not interpreted.
