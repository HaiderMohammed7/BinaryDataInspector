
#include <stdio.h>

#include "integer_inspector.h"

static void print_integer_result(
    DataType type,
    const void* value
)
{
    IntegerInspectionResult result;

    printf("\n========================================\n");

    if (!inspect_integer(type, value, &result))
    {
        printf("Inspection failed!\n");
        return;
    }

    printf("Type:         %s\n", result.type_info.type_name);
    printf("Size:         %zu bytes\n", result.type_info.size);
    printf("Signedness:   %s\n",
        result.type_info.signedness == SIGNED
        ? "Signed"
        : "Unsigned"
    );

    printf("Decimal:      %s\n", result.decimal);
    printf("Hexadecimal:  %s\n", result.hexadecimal);
    printf("Binary:       %s\n", result.binary);

    printf("Bytes:        ");

    for (size_t i = 0; i < result.byte_count; i++)
    {
        printf("%02X ", (unsigned int)result.bytes[i]);
    }

    printf("\n");
}

int main(void)
{
    char char_value = -25;

    signed char signed_char_value = -100;
    unsigned char unsigned_char_value = 250;

    short short_value = -30000;
    unsigned short unsigned_short_value = 60000;

    int int_value = -25;
    unsigned int unsigned_int_value = 4000000000U;

    long long_value = -100000L;
    unsigned long unsigned_long_value = 4000000000UL;

    long long long_long_value = -9000000000LL;

    unsigned long long unsigned_long_long_value =
        18446744073709551615ULL;

    float float_value = 3.14f;

    printf("       BINARY DATA INSPECTOR\n");

    print_integer_result(TYPE_CHAR, &char_value);

    print_integer_result(TYPE_SIGNED_CHAR, &signed_char_value);
    print_integer_result(TYPE_UNSIGNED_CHAR, &unsigned_char_value);

    print_integer_result(TYPE_SHORT, &short_value);
    print_integer_result(TYPE_UNSIGNED_SHORT, &unsigned_short_value);

    print_integer_result(TYPE_INT, &int_value);
    print_integer_result(TYPE_UNSIGNED_INT, &unsigned_int_value);

    print_integer_result(TYPE_LONG, &long_value);
    print_integer_result(TYPE_UNSIGNED_LONG, &unsigned_long_value);

    print_integer_result(TYPE_LONG_LONG, &long_long_value);

    print_integer_result(
        TYPE_UNSIGNED_LONG_LONG,
        &unsigned_long_long_value
    );

    printf("\n========================================\n");
    printf("Testing unsupported type (float): ");

    IntegerInspectionResult result;

    if (!inspect_integer(TYPE_FLOAT, &float_value, &result))
    {
        printf("PASSED\n");
    }
    else
    {
        printf("FAILED\n");
    }

    printf("========================================\n");

    return 0;
}
