#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <stddef.h>

typedef enum
{
    TYPE_CHAR,
    TYPE_SIGNED_CHAR,
    TYPE_UNSIGNED_CHAR,

    TYPE_SHORT,
    TYPE_UNSIGNED_SHORT,

    TYPE_INT,
    TYPE_UNSIGNED_INT,

    TYPE_LONG,
    TYPE_UNSIGNED_LONG,

    TYPE_LONG_LONG,
    TYPE_UNSIGNED_LONG_LONG,

    TYPE_FLOAT,
    TYPE_DOUBLE
} DataType;

typedef enum
{
    SIGNED,
    UNSIGNED,
    NOT_APPLICABLE
} Signedness;

typedef union
{
    long long signed_value;
    unsigned long long unsigned_value;
    long double floating_value;
} NumericValue;

typedef struct
{
    DataType type;
    Signedness signedness;
    const char* type_name;
    size_t size;
    NumericValue min_value;
    NumericValue max_value;
} TypeInfo;

#endif