#include "model.h"
#include <stddef.h>
#include <stdio.h>

int main(void) {
  for (size_t i = 0;; i++) {
    for (size_t j = 0; j < 16; j++) {
      size_t offset = i * 16 + j;
      if (offset >= model_tflite_len) {
        goto end;
      }
      printf("%02X ", model_tflite[offset]);
    }
    printf("\n");
  }
end:
  printf("\n");

  return 0;
}
