
#include <stdio.h>

#include "string_inspector.h"

int main(void)
{
    const char text[] = "Hello";

    StringInspectionResult result = { 0 };

    if (!inspect_string(text, &result))
    {
        printf("String inspection failed!\n");
        return 1;
    }

    printf("String: %s\n", result.value);
    printf("Length: %zu\n", result.length);
    printf("Storage Size: %zu bytes\n\n", result.storage_size);

    printf("%-10s %-10s %-10s %s\n",
        "Character",
        "ASCII",
        "Hex",
        "Binary");

    printf("------------------------------------------------\n");

    for (size_t i = 0; i < result.length; i++)
    {
        StringCharacterInfo* info = &result.characters[i];

        printf(
            "%-10c %-10u %-10s %s\n",
            info->character,
            (unsigned int)info->ascii_value,
            info->hexadecimal,
            info->binary
        );
    }

    free_string_inspection_result(&result);

    return 0;
}
