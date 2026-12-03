#include "log.h"
#include "model.h"
#include "utils.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void scan_root(const uint8_t model[], bool touched[], size_t offset);

int main(void) {
  bool touched[model_tflite_len] = {0};
  scan_root(model_tflite, touched, 0);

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

void scan_root(const uint8_t model[], bool touched[], size_t offset) {
  size_t root = parse_i32(model, touched, offset);
  log_inner("root: 0x%zX", root);

  char *identifier = parse_ascii_string(model, touched, offset + 4, 4);
  log_info("identifier: %s", identifier);
  free(identifier);
}
