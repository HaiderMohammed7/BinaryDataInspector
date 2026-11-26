#include "type_inspector.h"

#include <limits.h>
#include <float.h>

bool get_type_info(DataType type, TypeInfo* result)
{
    if (result == NULL) return false;

    switch (type)
    {
    case TYPE_CHAR:
    {
        result->type = TYPE_CHAR;
        result->type_name = "char";
        result->size = sizeof(char);

        if (CHAR_MIN < 0)
        {
            result->signedness = SIGNED;
            result->min_value.signed_value = CHAR_MIN;
            result->max_value.signed_value = CHAR_MAX;
        }
        else
        {
            result->signedness = UNSIGNED;
            result->min_value.unsigned_value = CHAR_MIN;
            result->max_value.unsigned_value = CHAR_MAX;
        }

        break;
    }

    case TYPE_SIGNED_CHAR:
    {
        result->type = TYPE_SIGNED_CHAR;
        result->type_name = "signed char";
        result->signedness = SIGNED;
        result->size = sizeof(signed char);

        result->min_value.signed_value = SCHAR_MIN;
        result->max_value.signed_value = SCHAR_MAX;

        break;
    }

    case TYPE_UNSIGNED_CHAR:
    {
        result->type = TYPE_UNSIGNED_CHAR;
        result->type_name = "unsigned char";
        result->signedness = UNSIGNED;
        result->size = sizeof(unsigned char);

        result->min_value.unsigned_value = 0;
        result->max_value.unsigned_value = UCHAR_MAX;

        break;
    }

    case TYPE_SHORT:
    {
        result->type = TYPE_SHORT;
        result->type_name = "short";
        result->signedness = SIGNED;
        result->size = sizeof(short);

        result->min_value.signed_value = SHRT_MIN;
        result->max_value.signed_value = SHRT_MAX;

        break;
    }

    case TYPE_UNSIGNED_SHORT:
    {
        result->type = TYPE_UNSIGNED_SHORT;
        result->type_name = "unsigned short";
        result->signedness = UNSIGNED;
        result->size = sizeof(unsigned short);

        result->min_value.unsigned_value = 0;
        result->max_value.unsigned_value = USHRT_MAX;

        break;
    }

    case TYPE_INT:
    {
        result->type = TYPE_INT;
        result->type_name = "int";
        result->signedness = SIGNED;
        result->size = sizeof(int);

        result->min_value.signed_value = INT_MIN;
        result->max_value.signed_value = INT_MAX;

        break;
    }

    case TYPE_UNSIGNED_INT:
    {
        result->type = TYPE_UNSIGNED_INT;
        result->type_name = "unsigned int";
        result->signedness = UNSIGNED;
        result->size = sizeof(unsigned int);

        result->min_value.unsigned_value = 0;
        result->max_value.unsigned_value = UINT_MAX;

        break;
    }

    case TYPE_LONG:
    {
        result->type = TYPE_LONG;
        result->type_name = "long";
        result->signedness = SIGNED;
        result->size = sizeof(long);

        result->min_value.signed_value = LONG_MIN;
        result->max_value.signed_value = LONG_MAX;

        break;
    }

    case TYPE_UNSIGNED_LONG:
    {
        result->type = TYPE_UNSIGNED_LONG;
        result->type_name = "unsigned long";
        result->signedness = UNSIGNED;
        result->size = sizeof(unsigned long);

        result->min_value.unsigned_value = 0;
        result->max_value.unsigned_value = ULONG_MAX;

        break;
    }

    case TYPE_LONG_LONG:
    {
        result->type = TYPE_LONG_LONG;
        result->type_name = "long long";
        result->signedness = SIGNED;
        result->size = sizeof(long long);

        result->min_value.signed_value = LLONG_MIN;
        result->max_value.signed_value = LLONG_MAX;

        break;
    }

    case TYPE_UNSIGNED_LONG_LONG:
    {
        result->type = TYPE_UNSIGNED_LONG_LONG;
        result->type_name = "unsigned long long";
        result->signedness = UNSIGNED;
        result->size = sizeof(unsigned long long);

        result->min_value.unsigned_value = 0;
        result->max_value.unsigned_value = ULLONG_MAX;

        break;
    }

    case TYPE_FLOAT:
    {
        result->type = TYPE_FLOAT;
        result->type_name = "float";
        result->signedness = NOT_APPLICABLE;
        result->size = sizeof(float);

        result->min_value.floating_value = -FLT_MAX;
        result->max_value.floating_value = FLT_MAX;

        break;
    }

    case TYPE_DOUBLE:
    {
        result->type = TYPE_DOUBLE;
        result->type_name = "double";
        result->signedness = NOT_APPLICABLE;
        result->size = sizeof(double);

        result->min_value.floating_value = -DBL_MAX;
        result->max_value.floating_value = DBL_MAX;

        break;
    }

    default: return false;
    }

    return true;
}