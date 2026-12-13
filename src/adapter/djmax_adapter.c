#include "djmax_adapter.h"
static int mock_start(const Chart *chart) { return chart ? 0 : -1; }
static void mock_stop(void) {}
static void mock_update(int32_t audio_time_ms) { (void)audio_time_ms; }
static const DjmaxAdapter mock_adapter = { mock_start, mock_stop, mock_update };
const DjmaxAdapter *djmax_adapter_mock(void) { return &mock_adapter; }
