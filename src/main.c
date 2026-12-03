#include "field.h"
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

void scan_string(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_i32(model, touched, base);
  log_inner("string offset: 0x%zX", offset);
  size_t string = base + offset;
  size_t len = parse_i32(model, touched, string);
  char *s = parse_ascii_string(model, touched, string + 4, len);
  log_info("string content: %s", s);
  free(s);
}

void explain_todo(const uint8_t model[], bool touched[], size_t values[],
                  size_t value_count) {}

void explain_schema(const uint8_t model[], bool touched[], size_t values[],
                    size_t value_count) {
  const struct field fields[] = {
      {
          .type = U32,
          .identifier = "version",
      },
      {
          .type = TABLES,
          .identifier = "operator_codes",
      },
      {
          .type = TABLES,
          .identifier = "subgraphs",
      },
      {
          .type = STRING,
          .identifier = "description",
      },
      {
          .type = TABLES,
          .identifier = "buffers",
      },
      {
          .type = ARRAY,
          .identifier = "metadata_buffer",
      },
      {
          .type = TABLES,
          .identifier = "metadata",
      },
      {
          .type = TABLES,
          .identifier = "signature_defs",
      },
      {
          .type = TABLES,
          .identifier = "external_buffer_groups",
      },
      {
          .type = TABLES,
          .identifier = "external_buffers",
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);

  size_t value_index = 0;
  for (size_t i = 0; i < field_count; i++) {
    struct field field = fields[i];
    if (value_index >= value_count || values[value_index] == 0) {
      log_info("schema.%s: %s", field.identifier, default_of(field.type));
      value_index += size_of(field.type);
      continue;
    }

    log_info("schema.%s start", field.identifier);
    switch (field.type) {
    case U32:;
      uint32_t content = parse_u32(model, touched, values[value_index]);
      log_info("schema.%s: %u", field.identifier, content);
      break;
    case ARRAY:
      // TODO
      break;
    case TABLES:
      scan_tabels(model, touched, values[value_index], explain_todo);
      break;
    case STRING:
      scan_string(model, touched, values[value_index]);
      break;
    default:
      fprintf(stderr, "switch for enum is not exausted!\n");
      abort();
    }
    log_info("schema.%s end", field.identifier);
    value_index += size_of(field.type);
  }
}
