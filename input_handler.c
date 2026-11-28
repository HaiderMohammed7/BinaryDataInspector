#include "input_handler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <float.h>

#define INPUT_BUFFER_SIZE 1024

static bool read_line(const char* prompt, char* buffer, size_t size)
{
    if (prompt == NULL || buffer == NULL || size < 2)
        return false;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return false;

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
        return true;
    }

    if (!feof(stdin))
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return false;
    }

    return true;
}

static bool has_valid_trailing_characters(const char* text)
{
    while (*text != '\0')
    {
        if (!isspace((unsigned char)*text))
            return false;

        text++;
    }

    return true;
}

static bool parse_signed(const char* text, long long* result)
{
    if (text == NULL || result == NULL)
        return false;

    errno = 0;

    char* end = NULL;
    long long value = strtoll(text, &end, 10);

    if (text == end || errno == ERANGE)
        return false;

    if (!has_valid_trailing_characters(end))
        return false;

    *result = value;
    return true;
}

static bool parse_unsigned(const char* text, unsigned long long* result)
{
    if (text == NULL || result == NULL)
        return false;

    while (isspace((unsigned char)*text))
    {
        text++;
    }

    if (*text == '-')
        return false;

    errno = 0;

    char* end = NULL;
    unsigned long long value = strtoull(text, &end, 10);

    if (text == end || errno == ERANGE)
        return false;

    if (!has_valid_trailing_characters(end))
        return false;

    *result = value;
    return true;
}

static bool parse_float_value(const char* text, float* result)
{
    if (text == NULL || result == NULL)
        return false;

    errno = 0;

    char* end = NULL;
    float value = strtof(text, &end);

    if (text == end || errno == ERANGE)
        return false;

    if (!has_valid_trailing_characters(end))
        return false;

    *result = value;
    return true;
}

static bool parse_double_value(const char* text, double* result)
{
    if (text == NULL || result == NULL)
        return false;

    errno = 0;

    char* end = NULL;
    double value = strtod(text, &end);

    if (text == end || errno == ERANGE)
        return false;

    if (!has_valid_trailing_characters(end))
        return false;

    *result = value;
    return true;
}

bool select_data_type(DataType* type)
{
    if (type == NULL)
        return false;

    char input[INPUT_BUFFER_SIZE];

    printf("\n===== Data Type Selection =====\n");
    printf("1. char\n");
    printf("2. signed char\n");
    printf("3. unsigned char\n");
    printf("4. short\n");
    printf("5. unsigned short\n");
    printf("6. int\n");
    printf("7. unsigned int\n");
    printf("8. long\n");
    printf("9. unsigned long\n");
    printf("10. long long\n");
    printf("11. unsigned long long\n");
    printf("12. float\n");
    printf("13. double\n");

    while (true)
    {
        if (!read_line("Select type (1-13): ", input, sizeof(input)))
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        long long choice;

        if (!parse_signed(input, &choice) || choice < 1 || choice > 13)
        {
            printf("Invalid selection. Choose a number from 1 to 13.\n");
            continue;
        }

        *type = (DataType)(choice - 1);
        return true;
    }
}

bool read_value(DataType type, InputValue* value)
{
    if (value == NULL)
        return false;

    char input[INPUT_BUFFER_SIZE];

    while (true)
    {
        if (!read_line("Enter value: ", input, sizeof(input)))
        {
            printf("Invalid or oversized input. Try again.\n");
            continue;
        }

        long long signed_value;
        unsigned long long unsigned_value;

        switch (type)
        {
        case TYPE_CHAR:
            if (CHAR_MIN < 0)
            {
                if (parse_signed(input, &signed_value) && signed_value >= CHAR_MIN && signed_value <= CHAR_MAX)
                {
                    value->char_value = (char)signed_value;
                    return true;
                }
            }
            else
            {
                if (parse_unsigned(input, &unsigned_value) && unsigned_value <= UCHAR_MAX)
                {
                    value->char_value = (char)unsigned_value;
                    return true;
                }
            }
            break;

        case TYPE_SIGNED_CHAR:
            if (parse_signed(input, &signed_value) && signed_value >= SCHAR_MIN && signed_value <= SCHAR_MAX)
            {
                value->signed_char_value = (signed char)signed_value;
                return true;
            }
            break;

        case TYPE_UNSIGNED_CHAR:
            if (parse_unsigned(input, &unsigned_value) && unsigned_value <= UCHAR_MAX)
            {
                value->unsigned_char_value = (unsigned char)unsigned_value;
                return true;
            }
            break;

        case TYPE_SHORT:
            if (parse_signed(input, &signed_value) && signed_value >= SHRT_MIN && signed_value <= SHRT_MAX)
            {
                value->short_value = (short)signed_value;
                return true;
            }
            break;

        case TYPE_UNSIGNED_SHORT:
            if (parse_unsigned(input, &unsigned_value) && unsigned_value <= USHRT_MAX)
            {
                value->unsigned_short_value = (unsigned short)unsigned_value;
                return true;
            }
            break;

        case TYPE_INT:
            if (parse_signed(input, &signed_value) && signed_value >= INT_MIN && signed_value <= INT_MAX)
            {
                value->int_value = (int)signed_value;
                return true;
            }
            break;

        case TYPE_UNSIGNED_INT:
            if (parse_unsigned(input, &unsigned_value) && unsigned_value <= UINT_MAX)
            {
                value->unsigned_int_value = (unsigned int)unsigned_value;
                return true;
            }
            break;

        case TYPE_LONG:
            if (parse_signed(input, &signed_value) && signed_value >= LONG_MIN && signed_value <= LONG_MAX)
            {
                value->long_value = (long)signed_value;
                return true;
            }
            break;

        case TYPE_UNSIGNED_LONG:
            if (parse_unsigned(input, &unsigned_value) && unsigned_value <= ULONG_MAX)
            {
                value->unsigned_long_value = (unsigned long)unsigned_value;
                return true;
            }
            break;

        case TYPE_LONG_LONG:
            if (parse_signed(input, &signed_value))
            {
                value->long_long_value = signed_value;
                return true;
            }
            break;

        case TYPE_UNSIGNED_LONG_LONG:
            if (parse_unsigned(input, &unsigned_value))
            {
                value->unsigned_long_long_value = unsigned_value;
                return true;
            }
            break;

        case TYPE_FLOAT:
            if (parse_float_value(input, &value->float_value))
                return true;
            break;

        case TYPE_DOUBLE:
            if (parse_double_value(input, &value->double_value))
                return true;
            break;

        default: return false;
        }

        printf("Invalid value or value out of range. Try again.\n");
    }
}

bool read_string(char* buffer, size_t buffer_size)
{
    if (buffer == NULL || buffer_size < 2)
        return false;

    while (true)
    {
        if (read_line("Enter string: ", buffer, buffer_size))
            return true;

        printf("Input is too long. Try again.\n");
    }
}