#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int8_t parse_i8(const uint8_t model[], bool touched[], size_t offset);
int16_t parse_i16(const uint8_t model[], bool touched[], size_t offset);
int32_t parse_i32(const uint8_t model[], bool touched[], size_t offset);
int64_t parse_i64(const uint8_t model[], bool touched[], size_t offset);
uint8_t parse_u8(const uint8_t model[], bool touched[], size_t offset);
uint32_t parse_u32(const uint8_t model[], bool touched[], size_t offset);
uint64_t parse_u64(const uint8_t model[], bool touched[], size_t offset);
float parse_f32(const uint8_t model[], bool touched[], size_t offset);
bool parse_bool(const uint8_t model[], bool touched[], size_t offset);
char *parse_ascii_string(const uint8_t model[], bool touched[], size_t offset,
                         size_t len);

#endif /* UTILS_H */
