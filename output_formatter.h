#ifndef OUTPUT_FORMATTER_H
#define OUTPUT_FORMATTER_H

#include <stdbool.h>

#include "inspection_results.h"
#include "data_types.h"
#include "endian_detector.h"

bool display_type_info(const TypeInfo* info);

bool display_integer_result(const IntegerInspectionResult* result);

bool display_float_result(const FloatInspectionResult* result);

bool display_string_result(const StringInspectionResult* result);

bool display_endianness(EndianType endian);

#endif