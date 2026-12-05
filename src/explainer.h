#ifndef EXPLAINER_H
#define EXPLAINER_H

#include "field.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void explain_nop(const uint8_t model[], bool touched[], const size_t values[],
                 size_t value_count);
void explain_todo(const uint8_t model[], bool touched[], const size_t values[],
                  size_t value_count);
void explain_general(const uint8_t model[], bool touched[],
                     const size_t values[], size_t value_count,
                     const char *identifier, const struct field fields[],
                     size_t field_count);

#endif /* EXPLAINER_H */
