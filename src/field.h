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
  ARRAYI32,
  ARRAYU8,
  TABLE,
  TABLES,
  STRING,
};

struct field {
  enum type type;
  const char *fallback;
  const char *identifier;
  explainer_t explainer;
};

size_t size_of(enum type type);

#endif /* FIELD_H */
