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
  case ARRAYI32:
  case ARRAYU8:
  case TABLE:
  case TABLES:
  case STRING:
    return 1;
  default:
    fprintf(stderr, "switch for enum is not exausted!\n");
    abort();
  }
}
