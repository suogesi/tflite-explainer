#include "field.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

const char *default_of(enum type type) {
  switch (type) {
  case U32:
    return "0";
  case ARRAY:
  case TABLES:
    return "<empty>";
  case STRING:
    return "<null>";
  default:
    fprintf(stderr, "switch for enum is not exausted!\n");
    abort();
  }
}

size_t size_of(enum type type) {
  switch (type) {
  case U32:
  case ARRAY:
  case TABLES:
  case STRING:
    return 1;
  default:
    fprintf(stderr, "switch for enum is not exausted!\n");
    abort();
  }
}
