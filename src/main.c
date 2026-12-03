#include "explainer.h"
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

void scan_root(const uint8_t model[], bool touched[]);
void scan_tabel(const uint8_t model[], bool touched[], size_t offset,
                explainer_t explainer);
void scan_tabels(const uint8_t model[], bool touched[], size_t base,
                 explainer_t explainer);
void scan_array_i32(const uint8_t model[], bool touched[], size_t base);
void scan_array_u8(const uint8_t model[], bool touched[], size_t base);
void scan_string(const uint8_t model[], bool touched[], size_t base);
void explain_nop(const uint8_t model[], bool touched[], const size_t values[],
                 size_t value_count);
void explain_todo(const uint8_t model[], bool touched[], const size_t values[],
                  size_t value_count);
void explain_general(const uint8_t model[], bool touched[],
                     const size_t values[], size_t value_count,
                     const char *identifier, const struct field fields[],
                     size_t field_count);
void explain_schema(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count);
void explain_operator_code(const uint8_t model[], bool touched[],
                           const size_t values[], size_t value_count);
void explain_subgraph(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count);
void explain_buffer(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count);
void explain_metadata(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count);
void explain_tensor(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count);
void explain_operator(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count);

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
  char *identifier = parse_ascii_string(model, touched, 4, 4);
  log_info("identifier: %s", identifier);
  free(identifier);

  log_info("schema start");
  scan_tabel(model, touched, 0, explain_schema);
  log_info("schema end");
}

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

void scan_array_u8(const uint8_t model[], bool touched[], size_t base) {
  size_t offset = parse_u8(model, touched, base);
  log_inner("array offset: 0x%zX", offset);
  size_t array = base + offset;
  size_t len = parse_u8(model, touched, array);
  log_inner("array len: %zu", len);
  for (size_t i = 0; i < len; i++) {
    size_t member = array + 4 + i * 1;
    log_info("array[%zu]: %d", i, parse_u8(model, touched, member));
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

void explain_nop(const uint8_t model[], bool touched[], const size_t values[],
                 size_t value_count) {
  fprintf(stderr, "a type with no need to explain shouldn't call explainer!");
  abort();
}

void explain_todo(const uint8_t model[], bool touched[], const size_t values[],
                  size_t value_count) {}

void explain_general(const uint8_t model[], bool touched[],
                     const size_t values[], size_t value_count,
                     const char *identifier, const struct field fields[],
                     size_t field_count) {
  size_t value_index = 0;
  for (size_t i = 0; i < field_count; i++) {
    struct field field = fields[i];
    if (value_index >= value_count || values[value_index] == 0) {
      log_info("%s.%s: %s", identifier, field.identifier, field.fallback);
      value_index += size_of(field.type);
      continue;
    }

    switch (field.type) {
    case I8: {
      int8_t content = parse_i8(model, touched, values[value_index]);
      log_info("%s.%s: %d", identifier, field.identifier, content);
      break;
    }
    case I32: {
      int32_t content = parse_i32(model, touched, values[value_index]);
      log_info("%s.%s: %d", identifier, field.identifier, content);
      break;
    }
    case U32: {
      uint32_t content = parse_u32(model, touched, values[value_index]);
      log_info("%s.%s: %u", identifier, field.identifier, content);
      break;
    }
    case U64: {
      uint64_t content = parse_u64(model, touched, values[value_index]);
      log_info("%s.%s: %lu", identifier, field.identifier, content);
      break;
    }
    case BOOL: {
      bool content = parse_bool(model, touched, values[value_index]);
      log_info("%s.%s: %s", identifier, field.identifier,
               content ? "true" : "false");
      break;
    }
    case BOOLS: {
      // TODO
    }
    case ARRAY_I32:
      log_info("%s.%s start", identifier, field.identifier);
      scan_array_i32(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case ARRAY_U8:
      log_info("%s.%s start", identifier, field.identifier);
      scan_array_u8(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case TABLE:
      log_info("%s.%s start", identifier, field.identifier);
      scan_tabel(model, touched, values[value_index], field.explainer);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case TABLES:
      log_info("%s.%s start", identifier, field.identifier);
      scan_tabels(model, touched, values[value_index], field.explainer);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case STRING:
      log_info("%s.%s start", identifier, field.identifier);
      scan_string(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case UNION_BUILTIN_OPTION:
      log_info("%s.%s start", identifier, field.identifier);
      // TODO
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case UNION_BUILTIN_OPTION2:
      log_info("%s.%s start", identifier, field.identifier);
      // TODO
      log_info("%s.%s end", identifier, field.identifier);
      break;
    default:
      fprintf(stderr, "switch for enum is not exausted!\n");
      abort();
    }
    value_index += size_of(field.type);
  }
}

void explain_schema(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = U32,
          .fallback = "0",
          .identifier = "version",
          .explainer = explain_nop,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "operator_codes",
          .explainer = explain_operator_code,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "subgraphs",
          .explainer = explain_subgraph,
      },
      {
          .type = STRING,
          .fallback = "<null>",
          .identifier = "description",
          .explainer = explain_nop,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "buffers",
          .explainer = explain_buffer,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "metadata_buffer",
          .explainer = explain_nop,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "metadata",
          .explainer = explain_metadata,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "signature_defs",
          .explainer =
              explain_todo, // TODO: 这个解释器暂时不予实现，因为样例模型不包含
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "external_buffer_groups",
          .explainer =
              explain_todo, // TODO: 这个解释器暂时不予实现，因为样例模型不包含
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "external_buffers",
          .explainer =
              explain_todo, // TODO: 这个解释器暂时不予实现，因为样例模型不包含
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count, "schema", fields,
                  field_count);
}

void explain_operator_code(const uint8_t model[], bool touched[],
                           const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = I8,
          .fallback = "0",
          .identifier = "deprecated_builtin_code",
          .explainer = explain_nop,
      },
      {
          .type = STRING,
          .fallback = "<null>",
          .identifier = "custom_code",
          .explainer = explain_nop,
      },
      {
          .type = I32,
          .fallback = "1",
          .identifier = "version",
          .explainer = explain_nop,
      },
      {
          .type = I32,
          .fallback = "0",
          .identifier = "builtin_code",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count, "schema.operator_codes",
                  fields, field_count);
}

void explain_subgraph(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = TABLES,
          .fallback = "0",
          .identifier = "tensors",
          .explainer = explain_tensor,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<null>",
          .identifier = "inputs",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_I32,
          .fallback = "1",
          .identifier = "outputs",
          .explainer = explain_nop,
      },
      {
          .type = TABLES,
          .fallback = "0",
          .identifier = "operators",
          .explainer = explain_operator,
      },
      {
          .type = STRING,
          .fallback = "0",
          .identifier = "name",
          .explainer = explain_nop,
      },
      {
          .type = I32,
          .fallback = "0",
          .identifier = "debug_metadata_index",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count, "schema.subgraphs",
                  fields, field_count);
}

void explain_buffer(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = ARRAY_U8,
          .fallback = "<empty>",
          .identifier = "data",
          .explainer = explain_nop,
      },
      {
          .type = U64,
          .fallback = "0",
          .identifier = "offset",
          .explainer = explain_nop,
      },
      {
          .type = U64,
          .fallback = "0",
          .identifier = "size",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count, "schema.buffers", fields,
                  field_count);
}

void explain_metadata(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = STRING,
          .fallback = "<null>",
          .identifier = "name",
          .explainer = explain_nop,
      },
      {
          .type = U32,
          .fallback = "0",
          .identifier = "buffer",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count, "schema.metadata",
                  fields, field_count);
}

void explain_tensor(const uint8_t model[], bool touched[],
                    const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "shape",
          .explainer = explain_nop,
      },
      {
          .type = I8,
          .fallback = "0",
          .identifier = "type",
          .explainer = explain_nop,
      },
      {
          .type = U32,
          .fallback = "0",
          .identifier = "buffer",
          .explainer = explain_nop,
      },
      {
          .type = STRING,
          .fallback = "<null>",
          .identifier = "name",
          .explainer = explain_nop,
      },
      {
          .type = TABLE,
          .fallback = "<null>",
          .identifier = "quantization",
          .explainer = explain_todo,
      },
      {
          .type = BOOL,
          .fallback = "false",
          .identifier = "is_variable",
          .explainer = explain_nop,
      },
      {
          .type = TABLE,
          .fallback = "<null>",
          .identifier = "sparsity",
          .explainer = explain_todo,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "shape_signature",
          .explainer = explain_nop,
      },
      {
          .type = BOOL,
          .fallback = "false",
          .identifier = "has_rank",
          .explainer = explain_nop,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "variant_tensors",
          .explainer = explain_todo,
      },
      {
          .type = U32,
          .fallback = "0",
          .identifier = "external_buffer",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count,
                  "schema.subgraphs.tensors", fields, field_count);
}

void explain_operator(const uint8_t model[], bool touched[],
                      const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = U32,
          .fallback = "0",
          .identifier = "opcode_index",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "inputs",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "outputs",
          .explainer = explain_nop,
      },
      {
          .type = UNION_BUILTIN_OPTION,
          .fallback = "<null>",
          .identifier = "builtin_options",
          .explainer = explain_todo,
      },
      {
          .type = ARRAY_U8,
          .fallback = "<empty>",
          .identifier = "custom_options",
          .explainer = explain_todo,
      },
      {
          .type = I8,
          .fallback = "0",
          .identifier = "custom_options_format",
          .explainer = explain_nop,
      },
      {
          .type = BOOLS,
          .fallback = "<empty>",
          .identifier = "mutating_variable_inputs",
          .explainer = explain_todo,
      },
      {
          .type = ARRAY_I32,
          .fallback = "<empty>",
          .identifier = "intermediates",
          .explainer = explain_nop,
      },
      {
          .type = U64,
          .fallback = "0",
          .identifier = "large_custom_options_offset",
          .explainer = explain_nop,
      },
      {
          .type = U64,
          .fallback = "0",
          .identifier = "large_custom_options_size",
          .explainer = explain_todo,
      },
      {
          .type = UNION_BUILTIN_OPTION2,
          .fallback = "<null>",
          .identifier = "builtin_options_2",
          .explainer = explain_todo,
      },
      {
          .type = I32,
          .fallback = "-1",
          .identifier = "debug_metadata_index",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count,
                  "schema.subgraphs.tensors", fields, field_count);
}
