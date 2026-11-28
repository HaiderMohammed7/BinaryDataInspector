#include "float_inspector.h"
#include "binary_utils.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <float.h>

static void extract_ieee754_fields(FloatInspectionResult* result, size_t exponent_bits, size_t fraction_bits)
{
    result->sign_bit = result->binary[0];

    memcpy(result->exponent, &result->binary[1], exponent_bits);

    result->exponent[exponent_bits] = '\0';

    memcpy(result->fraction, &result->binary[1 + exponent_bits], fraction_bits);

    result->fraction[fraction_bits] = '\0';

    result->exponent_length = exponent_bits;
    result->fraction_length = fraction_bits;
}

bool inspect_float(DataType type, const void* value, FloatInspectionResult* result)
{
    if (value == NULL || result == NULL)
        return false;

    memset(result, 0, sizeof(*result));

    if (type == TYPE_FLOAT)
    {
        if (sizeof(float) != sizeof(uint32_t) || FLT_RADIX != 2 || FLT_MANT_DIG != 24 || FLT_MAX_EXP != 128)
            return false;

        float number;
        uint32_t raw_value;

        memcpy(&number, value, sizeof(number));
        memcpy(&raw_value, value, sizeof(raw_value));

        result->type = TYPE_FLOAT;
        result->type_name = "float";
        result->size = sizeof(float);

        snprintf(result->decimal, sizeof(result->decimal), "%.*g", FLT_DECIMAL_DIG, (double)number);

        snprintf(result->hexadecimal, sizeof(result->hexadecimal), "0x%08" PRIX32, raw_value);

        if (!uint_to_binary(raw_value, 32, result->binary, sizeof(result->binary)))
            return false;

        extract_ieee754_fields(result, 8, 23);

        memcpy(result->bytes, value, sizeof(float));
    }
    else if (type == TYPE_DOUBLE)
    {
        if (sizeof(double) != sizeof(uint64_t) || FLT_RADIX != 2 || DBL_MANT_DIG != 53 || DBL_MAX_EXP != 1024)
            return false;

        double number;
        uint64_t raw_value;

        memcpy(&number, value, sizeof(number));
        memcpy(&raw_value, value, sizeof(raw_value));

        result->type = TYPE_DOUBLE;
        result->type_name = "double";
        result->size = sizeof(double);

        snprintf(result->decimal, sizeof(result->decimal), "%.*g", DBL_DECIMAL_DIG, number);

        snprintf(result->hexadecimal, sizeof(result->hexadecimal), "0x%016" PRIX64, raw_value);

        if (!uint_to_binary(raw_value, 64, result->binary, sizeof(result->binary)))
            return false;

        extract_ieee754_fields(result, 11, 52);

        memcpy(result->bytes, value, sizeof(double));
    }
    else
        return false;

    return true;
}