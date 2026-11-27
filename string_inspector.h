#ifndef STRING_INSPECTOR_H
#define STRING_INSPECTOR_H

#include <stdbool.h>
#include "inspection_results.h"

bool inspect_string(const char* value, StringInspectionResult* result);

void free_string_inspection_result(StringInspectionResult* result);

#endif