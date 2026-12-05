#ifndef SCANNER_H
#define SCANNER_H

#include "types.h"
#include <stdbool.h>
#include <stdint.h>

void scan_root(const uint8_t model[], bool touched[]);
void scan_tabel(const uint8_t model[], bool touched[], size_t offset,
                explainer_t explainer);
void scan_tabels(const uint8_t model[], bool touched[], size_t base,
                 explainer_t explainer);
void scan_array_i32(const uint8_t model[], bool touched[], size_t base);
void scan_array_u8(const uint8_t model[], bool touched[], size_t base);
void scan_array_f32(const uint8_t model[], bool touched[], size_t base);
void scan_i64s(const uint8_t model[], bool touched[], size_t base);
void scan_bools(const uint8_t model[], bool touched[], size_t base);
void scan_string(const uint8_t model[], bool touched[], size_t base);

#endif /* SCANNER_H */
