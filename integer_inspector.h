#ifndef INTEGER_INSPECTOR_H
#define INTEGER_INSPECTOR_H

#include <stdbool.h>

#include "inspection_results.h"

bool inspect_integer(DataType type, const void* value, IntegerInspectionResult* result);

#endif