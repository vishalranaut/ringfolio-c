#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { SLOTS = 8, PAYLOAD = 32, SLOT = PAYLOAD + 9 };
typedef struct {
  uint8_t data[SLOTS][SLOT];
} Ring;
uint32_t latest(const Ring *, uint8_t *);
bool append(Ring *, const uint8_t *, unsigned);
