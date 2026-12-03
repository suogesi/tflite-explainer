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
void scan_tabel(const uint8_t model[], bool touched[], size_t offset);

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

  scan_tabel(model, touched, root);
}

void scan_tabel(const uint8_t model[], bool touched[], size_t base) {
  size_t vtable_reversed_offset = parse_i32(model, touched, base);
  log_inner("vtable reversed offset: 0x%zX", vtable_reversed_offset);
  size_t vtable = base - vtable_reversed_offset;

  size_t guard_offset = parse_i16(model, touched, vtable);
  log_inner("guard offset: 0x%zX", guard_offset);

  size_t limit = parse_i16(model, touched, vtable + 2);
  log_inner("limit: 0x%zX", limit);

  assert((guard_offset % 2 == 0) && "guard_offset should be an even!");
  size_t offset_count = (guard_offset - 4) / 2;
  size_t offsets[offset_count];
  for (size_t i = 0; i < offset_count; i++) {
    size_t cur = vtable + 4 + i * 2;
    offsets[i] = parse_i16(model, touched, cur);
    assert((offsets[i] < limit) &&
           "offset in vtable should be less than limit!");
    log_inner("offsets[%zu]: 0x%zX", i, offsets[i]);
  }
}
