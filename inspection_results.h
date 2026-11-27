#ifndef INSPECTION_RESULTS_H
#define INSPECTION_RESULTS_H

#include "data_types.h"

#define MAX_INTEGER_DECIMAL_LENGTH 21
#define MAX_INTEGER_HEX_LENGTH     19
#define MAX_INTEGER_BINARY_LENGTH  65

typedef struct
{
    TypeInfo type_info;

    NumericValue value;

    char decimal[MAX_INTEGER_DECIMAL_LENGTH];
    char hexadecimal[MAX_INTEGER_HEX_LENGTH];
    char binary[MAX_INTEGER_BINARY_LENGTH];

    unsigned char bytes[sizeof(unsigned long long)];
    size_t byte_count;

} IntegerInspectionResult;


typedef struct
{
    unsigned char character;
    unsigned char ascii_value;

    char hexadecimal[3];
    char binary[9];

} StringCharacterInfo;

typedef struct
{
    const char* value;

    size_t length;
    size_t storage_size;

    const unsigned char* bytes;

    StringCharacterInfo* characters;

} StringInspectionResult;

#endif