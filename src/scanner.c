#include "scanner.h"
#include "log.h"
#include "types.h"
#include "utils.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void scan_tabel(const uint8_t model[], bool touched[], size_t base,
                explainer_t explainer) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("table offset: 0x%zX", offset);

  size_t root = base + offset;
  int32_t vtable_reversed_offset = parse_i32(model, touched, root);
  if (vtable_reversed_offset >= 0) {
    log_inner("vtable reversed offset: 0x%X", vtable_reversed_offset);
  } else {
    log_inner("vtable reversed offset: -0x%X", -vtable_reversed_offset);
  }
  size_t vtable = root - vtable_reversed_offset;

  size_t guard_offset = parse_i16(model, touched, vtable);
  log_inner("guard offset: 0x%zX", guard_offset);

  size_t limit = parse_i16(model, touched, vtable + 2);
  log_inner("limit: 0x%zX", limit);

  // 记住我们有 union 类型，此时两个连续的 offset 会被用于表示一个值
  assert((guard_offset % 2 == 0) && "guard_offset should be an even!");
  size_t value_count = (guard_offset - 4) / 2;
  size_t values[value_count];
  for (size_t i = 0; i < value_count; i++) {
    size_t cur = vtable + 4 + i * 2;
    size_t offset = parse_i16(model, touched, cur);
    assert((offset < limit) && "offset in vtable should be less than limit!");
    log_inner("offsets[%zu]: 0x%zX", i, offset);

    // offset 为 0 时，此项值缺省，此处应有 Option！
    if (offset == 0) {
      values[i] = 0;
    } else {
      values[i] = root + offset;
    }
  }

  explainer(model, touched, values, value_count);
}

void scan_tabels(const uint8_t model[], bool touched[], size_t base,
                 explainer_t explainer) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("table vector offset: 0x%zX", offset);

  size_t vector = base + offset;
  size_t len = parse_i32(model, touched, vector);
  log_inner("table vector len: 0x%zu", len);

  for (size_t i = 0; i < len; i++) {
    size_t element = vector + (i + 1) * 4;
    log_info("[%zu]:", i);
    scan_tabel(model, touched, element, explainer);
  }
}

void scan_array_i32(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("array offset: 0x%zX", offset);
  size_t array = base + offset;
  size_t len = parse_i32(model, touched, array);
  log_inner("array len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = array + 4 + i * 4;
    log_info("array[%zu]: %d", i, parse_i32(model, touched, member));
  }
}

void scan_i64s(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("i64s offset: 0x%zX", offset);
  size_t i64s = base + offset;
  size_t len = parse_i32(model, touched, i64s);
  log_inner("i64s len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = i64s + 4 + i * 4;
    log_info("array[%zu]: %ld", i, parse_i64(model, touched, member));
  }
}

void scan_array_u8(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("array offset: 0x%zX", offset);
  size_t array = base + offset;
  size_t len = parse_i32(model, touched, array);
  log_inner("array len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = array + 4 + i * 1;
    log_info("array[%zu]: %d", i, parse_u8(model, touched, member));
  }
}

void scan_array_f32(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("array offset: 0x%zX", offset);
  size_t array = base + offset;
  size_t len = parse_i32(model, touched, array);
  log_inner("array len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = array + 4 + i * 1;
    log_info("array[%zu]: %f", i, parse_f32(model, touched, member));
  }
}

void scan_bools(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("bools offset: 0x%zX", offset);
  size_t bools = base + offset;
  size_t len = parse_i32(model, touched, bools);
  log_inner("bools len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = bools + 4 + i * 1;
    log_info("array[%zu]: %s", i,
             parse_u8(model, touched, member) != 0 ? "true" : "false");
  }
}

void scan_string(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("string offset: 0x%zX", offset);
  size_t string = base + offset;
  size_t len = parse_i32(model, touched, string);
  char *s = parse_ascii_string(model, touched, string + 4, len);
  log_info("string content: %s", s);
  free(s);
}
