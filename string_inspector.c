#include "string_inspector.h"
#include "binary_utils.h"

#include <stdlib.h>
#include <string.h>

bool inspect_string(const char* value, StringInspectionResult* result)
{
    if (value == NULL || result == NULL)
        return false;

    result->value = NULL;
    result->length = 0;
    result->storage_size = 0;
    result->bytes = NULL;
    result->characters = NULL;

    size_t length = strlen(value);

    result->value = value;
    result->length = length;
    result->storage_size = length + 1;
    result->bytes = (const unsigned char*)value;

    if (length == 0)
        return true;

    result->characters = malloc(length * sizeof(StringCharacterInfo));

    if (result->characters == NULL)
    {
        result->value = NULL;
        result->length = 0;
        result->storage_size = 0;
        result->bytes = NULL;

        return false;
    }

    for (size_t i = 0; i < length; i++)
    {
        unsigned char character = (unsigned char)value[i];

        StringCharacterInfo* info = &result->characters[i];

        info->character = character;
        info->ascii_value = character;

        if (!uint_to_hex(character, info->hexadecimal, sizeof(info->hexadecimal)))
        {
            free_string_inspection_result(result);
            return false;
        }

        if (!uint_to_binary(character, 8, info->binary, sizeof(info->binary)))
        {
            free_string_inspection_result(result);
            return false;
        }
    }

    return true;
}

void free_string_inspection_result(StringInspectionResult* result)
{
    if (result == NULL)
    {
        return;
    }

    free(result->characters);

    result->characters = NULL;
    result->value = NULL;
    result->bytes = NULL;

    result->length = 0;
    result->storage_size = 0;
}