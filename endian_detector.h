#ifndef ENDIAN_DETECTOR_H
#define ENDIAN_DETECTOR_H

#include <stdbool.h>

typedef enum
{
    LITTLE_ENDIAN_ORDER,
    BIG_ENDIAN_ORDER,
    UNKNOWN_ENDIAN_ORDER
} EndianType;

EndianType detect_endianness(void);

const char* get_endian_name(EndianType endian);

#endif