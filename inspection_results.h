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

    char hexadecimal[5];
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

typedef struct
{
    DataType type;
    const char* type_name;

    size_t size;

    char decimal[64];
    char hexadecimal[19];
    char binary[65];

    char sign_bit;
    char exponent[12];
    char fraction[53];

    size_t exponent_length;
    size_t fraction_length;

    unsigned char bytes[sizeof(double)];

} FloatInspectionResult;

#endif