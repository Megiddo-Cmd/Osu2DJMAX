#include "video_decoder.h"

#include <strings.h>
#include <string.h>

int video_decoder_supported(const char *filename) {
    (void)filename;
    /* PSP codec and sceMpeg input format are not yet verified. */
    return 0;
}
