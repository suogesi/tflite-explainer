#include "model.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool touched[model_tflite_len] = {0};

void scan_root(const uint8_t model[], size_t offset);
int32_t parse_i32(const uint8_t model[], size_t offset);
char *parse_ascii_string(const uint8_t model[], size_t offset, size_t len);

int main(void) {
  scan_root(model_tflite, 0);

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

#define log_inner(format, ...)                                                 \
  printf("\x1b[90m[INNER] " format "\x1b[0m\n", __VA_ARGS__)
#define log_info(format, ...)                                                  \
  printf("\x1b[93m[INFO] " format "\x1b[0m\n", __VA_ARGS__)

void scan_root(const uint8_t model[], size_t offset) {
  log_inner("root: 0x%X", parse_i32(model, offset));
  char *identifier = parse_ascii_string(model, offset + 4, 4);
  log_info("identifier: %s", identifier);
  free(identifier);
}

int32_t parse_i32(const uint8_t model[], size_t offset) {
  uint32_t buffer = 0;
  buffer |= (uint32_t)model[offset];
  buffer |= (uint32_t)model[offset + 1] << 8;
  buffer |= (uint32_t)model[offset + 2] << 16;
  buffer |= (uint32_t)model[offset + 3] << 24;

  memset(touched + offset, true, 4);

  return (int32_t)buffer;
}

char *parse_ascii_string(const uint8_t model[], size_t offset, size_t len) {
  char *str = (char *)malloc(sizeof(char) * (len + 1));
  memcpy(str, &model[offset], len);
  str[len] = '\0';

  memset(touched + offset, true, len);

  return str;
}
