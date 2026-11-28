#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "data_types.h"
#include "inspection_results.h"

#include "input_handler.h"
#include "output_formatter.h"

#include "type_inspector.h"
#include "integer_inspector.h"
#include "float_inspector.h"
#include "string_inspector.h"

#include "endian_detector.h"
#include "memory_viewer.h"

static int show_main_menu(void)
{
    char input[32];

    printf("\n");
    printf("========================================\n");
    printf("       BINARY DATA INSPECTOR\n");
    printf("========================================\n");

    printf("1. Integer Inspector\n");
    printf("2. Floating-Point Inspector\n");
    printf("3. String Inspector\n");
    printf("4. Type Information\n");
    printf("5. Endianness Detector\n");
    printf("6. Memory Viewer\n");
    printf("\n0. Exit\n");

    while (true)
    {
        if (!read_string(input, sizeof(input)))
            return -1;

        errno = 0;

        char* end = NULL;
        long choice = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t')
        {
            end++;
        }

        if (errno == 0 && end != input && *end == '\0' && choice >= 0 && choice <= 6)
            return (int)choice;

        printf("Invalid selection. Choose 0-6: ");
    }
}

static const void* get_value_pointer(DataType type, const InputValue* value)
{
    if (value == NULL)
        return NULL;

    switch (type)
    {
    case TYPE_CHAR: return &value->char_value;

    case TYPE_SIGNED_CHAR: return &value->signed_char_value;

    case TYPE_UNSIGNED_CHAR: return &value->unsigned_char_value;

    case TYPE_SHORT: return &value->short_value;

    case TYPE_UNSIGNED_SHORT: return &value->unsigned_short_value;

    case TYPE_INT: return &value->int_value;

    case TYPE_UNSIGNED_INT: return &value->unsigned_int_value;

    case TYPE_LONG: return &value->long_value;

    case TYPE_UNSIGNED_LONG: return &value->unsigned_long_value;

    case TYPE_LONG_LONG: return &value->long_long_value;

    case TYPE_UNSIGNED_LONG_LONG: return &value->unsigned_long_long_value;

    case TYPE_FLOAT: return &value->float_value;

    case TYPE_DOUBLE: return &value->double_value;

    default: return NULL;
    }
}

static bool run_integer_inspector(void)
{
    DataType type;
    InputValue value;
    IntegerInspectionResult result;

    printf("\n===== INTEGER INSPECTOR =====\n");

    while (true)
    {
        if (!select_data_type(&type))
            return false;

        if (type <= TYPE_UNSIGNED_LONG_LONG)
            break;

        printf("Please select an integer type.\n");
    }

    if (!read_value(type, &value))
        return false;

    if (!inspect_integer(type, get_value_pointer(type, &value), &result))
    {
        printf("Integer inspection failed.\n");
        return false;
    }

    return display_integer_result(&result);
}

static bool run_float_inspector(void)
{
    DataType type;
    InputValue value;
    FloatInspectionResult result;

    printf("\n===== FLOATING-POINT INSPECTOR =====\n");

    while (true)
    {
        if (!select_data_type(&type))
            return false;

        if (type == TYPE_FLOAT || type == TYPE_DOUBLE)
            break;

        printf("Please select float or double.\n");
    }

    if (!read_value(type, &value))
        return false;

    if (!inspect_float(type, get_value_pointer(type, &value), &result))
    {
        printf("Floating-point inspection failed.\n");
        return false;
    }

    return display_float_result(&result);
}

static bool run_string_inspector(void)
{
    char input[MAX_INPUT_LENGTH];
    StringInspectionResult result;

    printf("\n===== STRING INSPECTOR =====\n");

    if (!read_string(input, sizeof(input)))
        return false;

    if (!inspect_string(input, &result))
    {
        printf("String inspection failed.\n");
        return false;
    }

    bool success = display_string_result(&result);

    free_string_inspection_result(&result);

    return success;
}

static bool run_type_information(void)
{
    DataType type;
    TypeInfo info;

    printf("\n===== TYPE INFORMATION =====\n");

    if (!select_data_type(&type))
        return false;

    if (!get_type_info(type, &info))
    {
        printf("Failed to get type information.\n");
        return false;
    }

    return display_type_info(&info);
}

static bool run_endianness_detector(void)
{
    EndianType endian = detect_endianness();

    return display_endianness(endian);
}

static bool run_memory_viewer(void)
{
    DataType type;
    InputValue value;
    TypeInfo info;

    printf("\n===== MEMORY VIEWER =====\n");

    if (!select_data_type(&type))
        return false;

    if (!read_value(type, &value))
        return false;

    if (!get_type_info(type, &info))
        return false;

    const void* memory = get_value_pointer(type, &value);

    if (memory == NULL)
        return false;

    printf("\nMemory Representation of %s:\n", info.type_name);

    return display_memory(memory, info.size);
}

int main(void)
{
    bool running = true;

    while (running)
    {
        int choice = show_main_menu();

        if (choice == -1)
        {
            printf("\nInput ended. Exiting program.\n");
            break;
        }

        switch (choice)
        {
        case 1:
            run_integer_inspector();
            break;

        case 2:
            run_float_inspector();
            break;

        case 3:
            run_string_inspector();
            break;

        case 4:
            run_type_information();
            break;

        case 5:
            run_endianness_detector();
            break;

        case 6:
            run_memory_viewer();
            break;

        case 0:
            printf("\nThank you for using Binary Data Inspector!\n");
            running = false;
            break;

        default:
            printf("Invalid option.\n");
            break;
        }
    }

    return 0;
}