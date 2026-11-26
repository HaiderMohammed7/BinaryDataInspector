#include "integer_inspector.h"
#include "type_inspector.h"

#include <stdio.h>
#include <string.h>
#include <limits.h>

bool inspect_integer(DataType type,const void* value,IntegerInspectionResult* result)
{
    if (value == NULL || result == NULL)
    {
        return false;
    }

    TypeInfo info;

    if (!get_type_info(type, &info))
    {
        return false;
    }

    if (info.signedness == NOT_APPLICABLE)
    {
        return false;
    }

    size_t bit_count = info.size * CHAR_BIT;

    if (info.size > sizeof(unsigned long long) || bit_count > MAX_INTEGER_BINARY_LENGTH - 1)
    {
        return false;
    }

    unsigned long long raw_value = 0;

    result->type_info = info;
    result->byte_count = info.size;

    memcpy(result->bytes, value, info.size);

    switch (type)
    {
    case TYPE_CHAR:
    {
        char number;
        memcpy(&number, value, sizeof(number));

        if (info.signedness == SIGNED)
        {
            result->value.signed_value = number;
            raw_value = (unsigned long long)(long long)number;

            snprintf(result->decimal, sizeof(result->decimal), "%lld", (long long)number);
        }
        else
        {
            unsigned char unsigned_number = (unsigned char)number;

            result->value.unsigned_value = unsigned_number;
            raw_value = unsigned_number;

            snprintf(result->decimal, sizeof(result->decimal), "%llu", (unsigned long long)unsigned_number);
        }

        break;
    }

    case TYPE_SIGNED_CHAR:
    {
        signed char number;
        memcpy(&number, value, sizeof(number));

        result->value.signed_value = number;
        raw_value = (unsigned long long)(long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%lld", (long long)number);

        break;
    }

    case TYPE_UNSIGNED_CHAR:
    {
        unsigned char number;
        memcpy(&number, value, sizeof(number));

        result->value.unsigned_value = number;
        raw_value = number;

        snprintf(result->decimal, sizeof(result->decimal), "%llu", (unsigned long long)number);

        break;
    }

    case TYPE_SHORT:
    {
        short number;
        memcpy(&number, value, sizeof(number));

        result->value.signed_value = number;
        raw_value = (unsigned long long)(long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%lld", (long long)number);

        break;
    }

    case TYPE_UNSIGNED_SHORT:
    {
        unsigned short number;
        memcpy(&number, value, sizeof(number));

        result->value.unsigned_value = number;
        raw_value = number;

        snprintf(result->decimal, sizeof(result->decimal), "%llu", (unsigned long long)number);

        break;
    }

    case TYPE_INT:
    {
        int number;
        memcpy(&number, value, sizeof(number));

        result->value.signed_value = number;
        raw_value = (unsigned long long)(long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%lld", (long long)number);

        break;
    }

    case TYPE_UNSIGNED_INT:
    {
        unsigned int number;
        memcpy(&number, value, sizeof(number));

        result->value.unsigned_value = number;
        raw_value = number;

        snprintf(result->decimal, sizeof(result->decimal), "%llu", (unsigned long long)number);

        break;
    }

    case TYPE_LONG:
    {
        long number;
        memcpy(&number, value, sizeof(number));

        result->value.signed_value = number;
        raw_value = (unsigned long long)(long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%lld", (long long)number);

        break;
    }

    case TYPE_UNSIGNED_LONG:
    {
        unsigned long number;
        memcpy(&number, value, sizeof(number));

        result->value.unsigned_value = number;
        raw_value = (unsigned long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%llu", (unsigned long long)number);

        break;
    }

    case TYPE_LONG_LONG:
    {
        long long number;
        memcpy(&number, value, sizeof(number));

        result->value.signed_value = number;
        raw_value = (unsigned long long)number;

        snprintf(result->decimal, sizeof(result->decimal), "%lld", number);

        break;
    }

    case TYPE_UNSIGNED_LONG_LONG:
    {
        unsigned long long number;
        memcpy(&number, value, sizeof(number));

        result->value.unsigned_value = number;
        raw_value = number;

        snprintf(result->decimal, sizeof(result->decimal), "%llu", number);

        break;
    }

    default: return false;
    }

    if (bit_count < sizeof(unsigned long long) * CHAR_BIT)
    {
        raw_value &= (1ULL << bit_count) - 1ULL;
    }

    snprintf(result->hexadecimal, sizeof(result->hexadecimal), "0x%llX", raw_value);

    for (size_t i = 0; i < bit_count; i++)
    {
        size_t bit_position = bit_count - 1 - i;

        result->binary[i] = ((raw_value >> bit_position) & 1ULL) ? '1' : '0';
    }

    result->binary[bit_count] = '\0';

    return true;
}