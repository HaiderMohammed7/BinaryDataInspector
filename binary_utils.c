#include "binary_utils.h"
#include <stdio.h>

bool uint_to_binary(uint64_t value, size_t bit_count, char* output, size_t output_size)
{
    if (output == NULL || bit_count == 0 || bit_count > 64 || output_size < bit_count + 1)
    {
        return false;
    }

    for (size_t i = 0; i < bit_count; i++)
    {
        size_t bit_position = bit_count - 1 - i;

        output[i] = ((value >> bit_position) & 1ULL) ? '1' : '0';
    }

    output[bit_count] = '\0';

    return true;
}

bool uint_to_hex(uint64_t value, char* output, size_t output_size)
{
    if (output == NULL || output_size == 0)
    {
        return false;
    }

    int written = snprintf(output, output_size, "0x%llX", (unsigned long long)value);

    if (written < 0 || (size_t)written >= output_size)
    {
        output[0] = '\0';
        return false;
    }

    return true;
}

bool get_bit(uint64_t value, size_t bit_position, unsigned int* bit)
{
    if (bit == NULL || bit_position >= 64)
    {
        return false;
    }

    *bit = (unsigned int)((value >> bit_position) & 1ULL);

    return true;
}