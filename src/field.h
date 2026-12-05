#ifndef FIELD_H
#define FIELD_H

#include "types.h"
#include <stddef.h>

enum type {
  I8,
  I32,
  U32,
  U64,
  BOOL,
  I64S,
  BOOLS, // 我们并不清楚它们和 array 的区别
  ARRAY_I32,
  ARRAY_U8,
  ARRAY_F32,
  TABLE,
  TABLES,
  STRING,
  UNION_BUILTIN_OPTIONS,
  UNION_BUILTIN_OPTIONS2,
  UNION_QUANTIZATION_DETAILS,
};

struct field {
  enum type type;
  const char *fallback;
  const char *identifier;
  explainer_t explainer;
};

size_t size_of(enum type type);

#endif /* FIELD_H */
