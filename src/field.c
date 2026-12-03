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
  case BOOLS:
  case ARRAY_I32:
  case ARRAY_U8:
  case TABLE:
  case TABLES:
  case STRING:
    return 1;
  case UNION_BUILTIN_OPTION:
  case UNION_BUILTIN_OPTION2:
    return 2;
  default:
    fprintf(stderr, "switch for enum is not exausted!\n");
    abort();
  }
}
