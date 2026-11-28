#include "output_formatter.h"

#include <stdio.h>
#include <ctype.h>

bool display_type_info(const TypeInfo* info)
{
    if (info == NULL || info->type_name == NULL)
        return false;

    const char* signedness_name;

    switch (info->signedness)
    {
    case SIGNED:
        signedness_name = "Signed";
        break;

    case UNSIGNED:
        signedness_name = "Unsigned";
        break;

    case NOT_APPLICABLE:
        signedness_name = "Not Applicable";
        break;

    default:
        signedness_name = "Unknown";
        break;
    }

    printf("\n========================================\n");
    printf("           TYPE INFORMATION\n");
    printf("========================================\n");

    printf("Type Name : %s\n", info->type_name);
    printf("Size      : %zu bytes\n", info->size);
    printf("Signedness: %s\n", signedness_name);

    if (info->signedness == SIGNED)
    {
        printf("Minimum   : %lld\n", info->min_value.signed_value);
        printf("Maximum   : %lld\n", info->max_value.signed_value);
    }
    else if (info->signedness == UNSIGNED)
    {
        printf("Minimum   : %llu\n", info->min_value.unsigned_value);
        printf("Maximum   : %llu\n", info->max_value.unsigned_value);
    }
    else
    {
        printf("Minimum   : %Lg\n", info->min_value.floating_value);
        printf("Maximum   : %Lg\n", info->max_value.floating_value);
    }

    printf("========================================\n");

    return true;
}

bool display_integer_result(const IntegerInspectionResult* result)
{
    if (result == NULL)
        return false;

    printf("\n========================================\n");
    printf("          INTEGER INSPECTION\n");
    printf("========================================\n");

    printf("Type       : %s\n", result->type_info.type_name);
    printf("Size       : %zu bytes\n", result->type_info.size);

    if (result->type_info.signedness == SIGNED)
    {
        printf("Signedness : Signed\n");
        printf("Decimal    : %lld\n", result->value.signed_value);
    }
    else
    {
        printf("Signedness : Unsigned\n");
        printf("Decimal    : %llu\n", result->value.unsigned_value);
    }

    printf("Hexadecimal: %s\n", result->hexadecimal);
    printf("Binary     : %s\n", result->binary);

    printf("\nMemory Bytes:\n");

    for (size_t i = 0; i < result->byte_count; i++)
    {
        printf("%02X ", result->bytes[i]);
    }

    printf("\n========================================\n");

    return true;
}

bool display_float_result(const FloatInspectionResult* result)
{
    if (result == NULL || result->type_name == NULL)
        return false;

    printf("\n========================================\n");
    printf("           FLOAT INSPECTION\n");
    printf("========================================\n");

    printf("Type       : %s\n", result->type_name);
    printf("Size       : %zu bytes\n", result->size);
    printf("Decimal    : %s\n", result->decimal);
    printf("Hexadecimal: %s\n", result->hexadecimal);
    printf("Binary     : %s\n", result->binary);

    printf("\nIEEE 754 REPRESENTATION\n");
    printf("----------------------------------------\n");

    printf("Sign Bit   : %c\n", result->sign_bit);
    printf("Exponent   : %s\n", result->exponent);
    printf("Fraction   : %s\n", result->fraction);

    printf("\nMemory Bytes:\n");

    for (size_t i = 0; i < result->size; i++)
    {
        printf("%02X ", result->bytes[i]);
    }

    printf("\n========================================\n");

    return true;
}

bool display_string_result(const StringInspectionResult* result)
{
    if (result == NULL || result->value == NULL)
        return false;

    printf("\n========================================\n");
    printf("           STRING INSPECTION\n");
    printf("========================================\n");

    printf("String      : \"%s\"\n", result->value);
    printf("Length      : %zu characters/bytes\n", result->length);
    printf("Storage Size: %zu bytes\n", result->storage_size);

    printf("\nCharacter Information:\n");
    printf("----------------------------------------\n");

    printf("%-10s %-10s %-10s %-10s\n", "Character", "ASCII", "Hex", "Binary");

    for (size_t i = 0; i < result->length; i++)
    {
        const StringCharacterInfo* character = &result->characters[i];

        if (isprint(character->character))
        {
            printf("%-10c ", character->character);
        }
        else
        {
            printf("%-10s ", ".");
        }

        printf("%-10u %-10s %-10s\n", character->ascii_value, character->hexadecimal, character->binary);
    }

    printf("\nMemory Bytes:\n");

    for (size_t i = 0; i < result->storage_size; i++)
    {
        printf("%02X ", result->bytes[i]);
    }

    printf("\n========================================\n");

    return true;
}

bool display_endianness(EndianType endian)
{
    const char* endian_name = get_endian_name(endian);

    if (endian_name == NULL)
        return false;

    printf("\n========================================\n");
    printf("           ENDIANNESS\n");
    printf("========================================\n");

    printf("System Byte Order: %s\n", endian_name);

    printf("========================================\n");

    return true;
}