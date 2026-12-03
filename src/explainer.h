#ifndef EXPLAINER_H
#define EXPLAINER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef void (*explainer_t)(const uint8_t[], bool[], const size_t[], size_t);

#endif /* EXPLAINER_H */
