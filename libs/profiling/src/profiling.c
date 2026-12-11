#include "profiling/profiling.h"
#if PROFILING_ENABLED
#include "pico/stdlib.h"
typedef struct { const char *name; uint32_t started, max; uint64_t count, total; } stopwatch_t;
static stopwatch_t watches[PROFILING_COUNT];
void profiling_stopwatch_init(unsigned id, const char *name) { if (id < PROFILING_COUNT) watches[id].name = name; }
void profiling_start(unsigned id) { if (id < PROFILING_COUNT) watches[id].started = time_us_32(); }
void profiling_stop(unsigned id) {
    if (id >= PROFILING_COUNT) return;
    stopwatch_t *w = &watches[id]; uint32_t elapsed = time_us_32() - w->started;
    w->count++; w->total += elapsed; if (elapsed > w->max) w->max = elapsed;
}
bool profiling_get(unsigned id, profiling_result_t *result) {
    if (id >= PROFILING_COUNT || !result || !watches[id].name) return false;
    stopwatch_t *w = &watches[id];
    result->name = w->name; result->count = w->count; result->max_us = w->max;
    result->mean_us = w->count ? (double)w->total / (double)w->count : 0; return true;
}
void profiling_reset(void) { for (unsigned i = 0; i < PROFILING_COUNT; i++) { watches[i].count = 0; watches[i].total = 0; watches[i].max = 0; } }
#endif

