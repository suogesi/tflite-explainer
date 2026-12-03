#ifndef FIELD_H
#define FIELD_H

#include "explainer.h"
#include <stddef.h>

enum type {
  U32,
  ARRAY,
  TABLES,
  STRING,
};

struct field {
  enum type type;
  const char *identifier;
  explainer_t explainer;
};

const char *default_of(enum type type);
size_t size_of(enum type type);

#endif /* FIELD_H */
