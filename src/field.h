#ifndef FIELD_H
#define FIELD_H

#include "explainer.h"
#include <stddef.h>

enum type {
  I8,
  I32,
  U32,
  U64,
  BOOL,
  BOOLS,
  ARRAY_I32,
  ARRAY_U8,
  TABLE,
  TABLES,
  STRING,
  UNION_BUILTIN_OPTION,
  UNION_BUILTIN_OPTION2,
};

struct field {
  enum type type;
  const char *fallback;
  const char *identifier;
  explainer_t explainer;
};

size_t size_of(enum type type);

#endif /* FIELD_H */
