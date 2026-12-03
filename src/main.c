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
void explain_todo(const uint8_t model[], bool touched[], size_t values[],
                  size_t value_count);
void explain_schema(const uint8_t model[], bool touched[], size_t values[],
                    size_t value_count);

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

  log_info("schema start");
  scan_tabel(model, touched, root, explain_schema);
  log_info("schema end");
}

void scan_tabel(const uint8_t model[], bool touched[], size_t base,
                explainer_t explainer) {
  int32_t vtable_reversed_offset = parse_i32(model, touched, base);
  if (vtable_reversed_offset >= 0) {
    log_inner("vtable reversed offset: 0x%X", vtable_reversed_offset);
  } else {
    log_inner("vtable reversed offset: -0x%X", -vtable_reversed_offset);
  }
  size_t vtable = base - vtable_reversed_offset;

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
      values[i] = base + offset;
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
    size_t element_ref = vector + (i + 1) * 4;
    size_t element_offset = parse_i32(model, touched, element_ref);
    log_inner("table vector element_refs[%zu] offset: 0x%zX", i,
              element_offset);
    size_t element = element_ref + element_offset;
    scan_tabel(model, touched, element, explainer);
  }
}

void try_explain_string(const uint8_t model[], bool touched[], size_t values[],
                        size_t value_count, size_t index,
                        const char *identifier) {
  if (index >= value_count || values[index] == 0) {
    log_info("%s: <null>", identifier);
  } else {
    log_info("%s start", identifier);
    size_t offset = parse_i32(model, touched, values[index]);
    log_inner("string offset: 0x%zX", offset);
    size_t string = values[index] + offset;
    size_t len = parse_i32(model, touched, string);
    char *s = parse_ascii_string(model, touched, string + 4, len);
    log_info("%s: %s", identifier, s);
    free(s);
    log_info("%s end", identifier);
  }
}

void try_explain_tables(const uint8_t model[], bool touched[], size_t values[],
                        size_t value_count, size_t index,
                        const char *identifier, explainer_t explainer) {
  if (index >= value_count || values[index] == 0) {
    log_info("%s: <empty>", identifier);
  } else {
    log_info("%s start", identifier);
    scan_tabels(model, touched, values[index], explainer);
    log_info("%s end", identifier);
  }
}

void explain_todo(const uint8_t model[], bool touched[], size_t values[],
                  size_t value_count) {}

void explain_schema(const uint8_t model[], bool touched[], size_t values[],
                    size_t value_count) {
  uint32_t version = values[0] == 0 ? 0 : parse_u32(model, touched, values[0]);
  log_info("schema.version: %u", version);

  try_explain_tables(model, touched, values, value_count, 1,
                     "schema.operator_codes", explain_todo);

  try_explain_tables(model, touched, values, value_count, 2, "schema.subgraphs",
                     explain_todo);

  try_explain_string(model, touched, values, value_count, 3,
                     "schema.description");

  try_explain_tables(model, touched, values, value_count, 4, "schema.buffers",
                     explain_todo);

  // TODO: 5 metadata_buffer

  try_explain_tables(model, touched, values, value_count, 6, "schema.metadata",
                     explain_todo);

  try_explain_tables(model, touched, values, value_count, 7,
                     "schema.signature_defs", explain_todo);

  try_explain_tables(model, touched, values, value_count, 8,
                     "schema.external_buffer_groups", explain_todo);

  try_explain_tables(model, touched, values, value_count, 9,
                     "schema.external_buffers", explain_todo);
}
