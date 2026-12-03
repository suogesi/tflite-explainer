#include "log.h"
#include "model.h"
#include "utils.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*explainer_t)(const uint8_t[], bool[], size_t[], size_t);

void scan_root(const uint8_t model[], bool touched[]);
void scan_tabel(const uint8_t model[], bool touched[], size_t offset,
                explainer_t explainer);
void explain_schema(const uint8_t model[], bool touched[], size_t fields[],
                    size_t field_count);

int main(void) {
  bool touched[model_tflite_len] = {0};
  scan_root(model_tflite, touched);

  printf("unreaded bytes:\n");
  for (size_t i = 0;; i++) {
    for (size_t j = 0; j < 16; j++) {
      size_t offset = i * 16 + j;
      if (offset >= model_tflite_len) {
        goto end;
      }
      if (touched[offset]) {
        printf("   ");
      } else {
        printf("%02X ", model_tflite[offset]);
      }
    }
    printf("\n");
  }
end:
  printf("\n");

  return 0;
}

void scan_root(const uint8_t model[], bool touched[]) {
  size_t root = parse_i32(model, touched, 0);
  log_inner("root: 0x%zX", root);

  char *identifier = parse_ascii_string(model, touched, 4, 4);
  log_info("identifier: %s", identifier);
  free(identifier);

  scan_tabel(model, touched, root, explain_schema);
}

void scan_tabel(const uint8_t model[], bool touched[], size_t base,
                explainer_t explainer) {
  size_t vtable_reversed_offset = parse_i32(model, touched, base);
  log_inner("vtable reversed offset: 0x%zX", vtable_reversed_offset);
  size_t vtable = base - vtable_reversed_offset;

  size_t guard_offset = parse_i16(model, touched, vtable);
  log_inner("guard offset: 0x%zX", guard_offset);

  size_t limit = parse_i16(model, touched, vtable + 2);
  log_inner("limit: 0x%zX", limit);

  // 记住我们有 union 类型，此时两个连续的 offset 会被用于表示一个值
  assert((guard_offset % 2 == 0) && "guard_offset should be an even!");
  size_t field_count = (guard_offset - 4) / 2;
  size_t fields[field_count];
  for (size_t i = 0; i < field_count; i++) {
    size_t cur = vtable + 4 + i * 2;
    size_t offset = parse_i16(model, touched, cur);
    assert((offset < limit) && "offset in vtable should be less than limit!");
    log_inner("offsets[%zu]: 0x%zX", i, offset);

    // offset 为 0 时，此项值缺省，此处应有 Option！
    if (offset == 0) {
      fields[i] = 0;
    } else {
      fields[i] = base + offset;
    }
  }

  explainer(model, touched, fields, field_count);
}

void explain_schema(const uint8_t model[], bool touched[], size_t fields[],
                    size_t field_count) {
  uint32_t version = fields[0] == 0 ? 0 : parse_u32(model, touched, fields[0]);
  log_info("version: %u", version);

  
}
