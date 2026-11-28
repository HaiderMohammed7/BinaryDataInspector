#ifndef FLOAT_INSPECTOR_H
#define FLOAT_INSPECTOR_H

#include <stdbool.h>

#include "inspection_results.h"

bool inspect_float(DataType type, const void* value, FloatInspectionResult* result);

#endif