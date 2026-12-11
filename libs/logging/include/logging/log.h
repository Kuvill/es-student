#pragma once
#include <stdio.h>
#define LOG_LEVEL_ERR 1
#define LOG_LEVEL_INF 2
#define LOG_LEVEL_DBG 3
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INF
#endif
#define LOG_MSG(level, tag, ...) do { if (LOG_LEVEL >= level) { printf("%s %s:%d ", tag, __func__, __LINE__); printf(__VA_ARGS__); } } while (0)
#define LOG_ERR(...) LOG_MSG(LOG_LEVEL_ERR, "err", __VA_ARGS__)
#define LOG_INF(...) LOG_MSG(LOG_LEVEL_INF, "inf", __VA_ARGS__)
#define LOG_DBG(...) LOG_MSG(LOG_LEVEL_DBG, "dbg", __VA_ARGS__)

