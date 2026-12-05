#include "explainer.h"
#include "field.h"
#include "log.h"
#include "model.h"
#include "scanner.h"
#include "utils.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
void explain_quantization(const uint8_t model[], bool touched[],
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
          .explainer = explain_todo,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "external_buffer_groups",
          .explainer = explain_todo,
      },
      {
          .type = TABLES,
          .fallback = "<empty>",
          .identifier = "external_buffers",
          .explainer = explain_todo,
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
          .explainer = explain_quantization,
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
          .type = UNION_BUILTIN_OPTIONS,
          .fallback = "<null>",
          .identifier = "builtin_options",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_U8,
          .fallback = "<empty>",
          .identifier = "custom_options",
          .explainer = explain_nop,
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
          .explainer = explain_nop,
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
          .explainer = explain_nop,
      },
      {
          .type = UNION_BUILTIN_OPTIONS2,
          .fallback = "<null>",
          .identifier = "builtin_options_2",
          .explainer = explain_nop,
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
                  "schema.subgraphs.operators", fields, field_count);
}

void explain_quantization(const uint8_t model[], bool touched[],
                          const size_t values[], size_t value_count) {
  const struct field fields[] = {
      {
          .type = ARRAY_F32,
          .fallback = "<empty>",
          .identifier = "min",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_F32,
          .fallback = "<empty>",
          .identifier = "max",
          .explainer = explain_nop,
      },
      {
          .type = ARRAY_F32,
          .fallback = "<empty>",
          .identifier = "scale",
          .explainer = explain_nop,
      },
      {
          .type = I64S,
          .fallback = "<empty>",
          .identifier = "zero_point",
          .explainer = explain_nop,
      },
      {
          .type = UNION_QUANTIZATION_DETAILS,
          .fallback = "<null>",
          .identifier = "details",
          .explainer = explain_nop,
      },
      {
          .type = I32,
          .fallback = "0",
          .identifier = "quantized_dimension",
          .explainer = explain_nop,
      },
  };
  const size_t field_count = sizeof(fields) / sizeof(fields[0]);
  explain_general(model, touched, values, value_count,
                  "schema.subgraphs.tensors.quantization", fields, field_count);
}
