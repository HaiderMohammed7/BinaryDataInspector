#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <stdbool.h>
#include <stddef.h>

#include "data_types.h"

#define MAX_INPUT_LENGTH 1024

typedef union
{
    char char_value;

    signed char signed_char_value;
    unsigned char unsigned_char_value;

    short short_value;
    unsigned short unsigned_short_value;

    int int_value;
    unsigned int unsigned_int_value;

    long long_value;
    unsigned long unsigned_long_value;

    long long long_long_value;
    unsigned long long unsigned_long_long_value;

    float float_value;
    double double_value;

    char string_value[MAX_INPUT_LENGTH];

} InputValue;

bool select_data_type(DataType* type);

bool read_value(DataType type, InputValue* value);

bool read_string(char* buffer, size_t buffer_size);

#endif