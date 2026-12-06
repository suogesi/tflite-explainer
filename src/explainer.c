#include "builtin_options.h"
#include "field.h"
#include "log.h"
#include "scanner.h"
#include "utils.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void explain_general(const uint8_t model[], bool touched[],
                     const size_t values[], size_t value_count,
                     const char *identifier, const struct field fields[],
                     size_t field_count) {
  size_t value_index = 0;
  for (size_t i = 0; i < field_count; i++) {
    struct field field = fields[i];
    if (value_index >= value_count) {
      log_info("%s.%s: %s (fallback for out of bound)", identifier,
               field.identifier, field.fallback);
      value_index += size_of(field.type);
      continue;
    }
    if (values[value_index] == 0) {
      log_info("%s.%s: %s (fallback for null offset)", identifier,
               field.identifier, field.fallback);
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
    case I64S:
      log_info("%s.%s start", identifier, field.identifier);
      scan_i64s(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case BOOLS:
      log_info("%s.%s start", identifier, field.identifier);
      scan_bools(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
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
    case ARRAY_F32:
      log_info("%s.%s start", identifier, field.identifier);
      scan_array_f32(model, touched, values[value_index]);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    case TABLE:
      scan_tabel(model, touched, values[value_index], field.explainer);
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
    case UNION_BUILTIN_OPTIONS: {
      log_info("%s.%s start", identifier, field.identifier);
      uint8_t type = parse_u8(model, touched, values[value_index]);
      log_inner("union type: %u", type);
      scan_builtin_options(model, touched, values[value_index + 1], type);
      log_info("%s.%s end", identifier, field.identifier);
      break;
    }
    case UNION_BUILTIN_OPTIONS2: {
      log_info("%s.%s start", identifier, field.identifier);
      uint8_t type = parse_u8(model, touched, values[value_index]);
      log_info("union type: %u", type);
      fprintf(stderr, "not implmented yet!\n");
      abort();
      log_info("%s.%s end", identifier, field.identifier);
      break;
    }
    case UNION_QUANTIZATION_DETAILS: {
      log_info("%s.%s start", identifier, field.identifier);
      uint8_t type = parse_u8(model, touched, values[value_index]);
      log_info("union type: %u", type);
      fprintf(stderr, "not implmented yet!\n");
      abort();
      log_info("%s.%s end", identifier, field.identifier);
      break;
    }
    default:
      fprintf(stderr, "switch for enum is not exausted!\n");
      abort();
    }
    value_index += size_of(field.type);
  }
}

void explain_nop(const uint8_t model[], bool touched[], const size_t values[],
                 size_t value_count) {
  fprintf(stderr, "a type with no need to explain shouldn't call explainer!");
  abort();
}

void explain_todo(const uint8_t model[], bool touched[], const size_t values[],
                  size_t value_count) {
  fprintf(stderr, "this explainer should be done now!\n");
  abort();
}
