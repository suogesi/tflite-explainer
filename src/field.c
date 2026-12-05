#include "field.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

size_t size_of(enum type type) {
  switch (type) {
  case I8:
  case I32:
  case U32:
  case U64:
  case BOOL:
  case I64S:
  case BOOLS:
  case ARRAY_I32:
  case ARRAY_U8:
  case ARRAY_F32:
  case TABLE:
  case TABLES:
  case STRING:
    return 1;
  case UNION_BUILTIN_OPTIONS:
  case UNION_BUILTIN_OPTIONS2:
  case UNION_QUANTIZATION_DETAILS:
    return 2;
  default:
    fprintf(stderr, "switch for enum is not exausted!\n");
    abort();
  }
}
