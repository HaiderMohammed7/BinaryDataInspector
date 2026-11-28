
#include <stdio.h>

#include "binary_utils.h"

int main(void)
{
    char binary[65];
    char hexadecimal[19];

    unsigned int bit;

    uint64_t value = 25;

    if (uint_to_binary(value, 8, binary, sizeof(binary)))
    {
        printf("Binary: %s\n", binary);
    }

    if (uint_to_hex(4660, hexadecimal, sizeof(hexadecimal)))
    {
        printf("Hexadecimal: %s\n", hexadecimal);
    }

    if (get_bit(value, 3, &bit))
    {
        printf("Bit 3: %u\n", bit);
    }

    return 0;
}
