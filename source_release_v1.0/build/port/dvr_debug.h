#ifndef SOURCE_DVR_DEBUG_H
#define SOURCE_DVR_DEBUG_H

#include <stdio.h>

#define ERR_PRINT(fmt, ...) fprintf(stderr, fmt, ##__VA_ARGS__)

#endif
