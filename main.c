
#include <stdio.h>

#include "output_formatter.h"
#include "type_inspector.h"
#include "integer_inspector.h"
#include "float_inspector.h"
#include "string_inspector.h"

int main(void)
{
    TypeInfo type_info;
    IntegerInspectionResult integer_result;
    FloatInspectionResult float_result;
    StringInspectionResult string_result;

    int integer_value = -250;
    float float_value = 3.14f;
    const char* text = "Hello";

    /* Test 1: Type Information */

    printf("\n\nTEST 1: TYPE INFORMATION\n");

    if (!get_type_info(TYPE_INT, &type_info))
        return 1;

    if (!display_type_info(&type_info))
        return 1;


    /* Test 2: Integer Inspection */

    printf("\n\nTEST 2: INTEGER INSPECTION\n");

    if (!inspect_integer(TYPE_INT, &integer_value, &integer_result))
        return 1;

    if (!display_integer_result(&integer_result))
        return 1;


    /* Test 3: Float Inspection */

    printf("\n\nTEST 3: FLOAT INSPECTION\n");

    if (!inspect_float(TYPE_FLOAT, &float_value, &float_result))
        return 1;

    if (!display_float_result(&float_result))
        return 1;


    /* Test 4: String Inspection */

    printf("\n\nTEST 4: STRING INSPECTION\n");

    if (!inspect_string(text, &string_result))
        return 1;

    if (!display_string_result(&string_result))
    {
        free_string_inspection_result(&string_result);
        return 1;
    }

    free_string_inspection_result(&string_result);


    /* Test 5: Endianness */

    printf("\n\nTEST 5: ENDIANNESS\n");

    if (!display_endianness(detect_endianness()))
        return 1;


    printf("\n\nAll Output Formatter Tests Passed!\n");

    return 0;
}
