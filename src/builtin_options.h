#ifndef BUILTIN_OPTIONS_H
#define BUILTIN_OPTIONS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void scan_builtin_options(const uint8_t model[], bool touched[], size_t base,
                          uint8_t type);

#endif /* BUILTIN_OPTIONS_H */
