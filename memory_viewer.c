#include "memory_viewer.h"

#include <stdio.h>
#include <ctype.h>

#define BYTES_PER_ROW 16

bool display_memory(const void* memory, size_t size)
{
    if (memory == NULL || size == 0)
    {
        return false;
    }

    const unsigned char* bytes = (const unsigned char*)memory;

    printf("\nMemory Hex Dump\n");

    printf("---------------------------------------------------------------\n");
    printf("Offset   Hex Bytes                                      ASCII\n");
    printf("---------------------------------------------------------------\n");

    for (size_t offset = 0; offset < size; offset += BYTES_PER_ROW)
    {
        size_t remaining = size - offset;

        size_t row_size = remaining < BYTES_PER_ROW ? remaining : BYTES_PER_ROW;

        printf("%08zX  ", offset);

        for (size_t i = 0; i < BYTES_PER_ROW; i++)
        {
            if (i < row_size)
            {
                printf("%02X ", (unsigned int)bytes[offset + i]);
            }
            else
            {
                printf("   ");
            }

            if (i == 7)
            {
                printf(" ");
            }
        }

        printf(" |");

        for (size_t i = 0; i < row_size; i++)
        {
            unsigned char byte = bytes[offset + i];

            if (isprint(byte))
            {
                printf("%c", byte);
            }
            else
            {
                printf(".");
            }
        }

        printf("|\n");
    }

    printf("---------------------------------------------------------------\n");

    return true;
}