#include "endian_detector.h"

#include <stdint.h>
#include <string.h>

EndianType detect_endianness(void)
{
    uint16_t value = 1;
    unsigned char first_byte;

    memcpy(&first_byte, &value, sizeof(first_byte));

    if (first_byte == 1)
    {
        return LITTLE_ENDIAN_ORDER;
    }

    if (first_byte == 0)
    {
        return BIG_ENDIAN_ORDER;
    }

    return UNKNOWN_ENDIAN_ORDER;
}

const char* get_endian_name(EndianType endian)
{
    switch (endian)
    {
    case LITTLE_ENDIAN_ORDER: return "Little Endian";

    case BIG_ENDIAN_ORDER: return "Big Endian";

    default: return "Unknown Endianness";
    }
}