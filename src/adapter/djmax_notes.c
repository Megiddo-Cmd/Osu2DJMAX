#include "djmax_notes.h"
int djmax_notes_validate(const Chart *chart) {
    if (!chart || chart->key_count < 4 || chart->key_count > 8) return -1;
    if (chart->note_count > CHART_MAX_NOTES) return -2;
    for (uint32_t i = 0; i < chart->note_count; ++i)
        if (chart->notes[i].lane >= chart->key_count) return -3;
    return 0;
}
