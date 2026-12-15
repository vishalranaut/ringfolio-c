#include "engine.h"
#include <string.h>
static uint32_t crc(const uint8_t *d, size_t n) {
  uint32_t v = UINT32_MAX;
  for (size_t i = 0; i < n; i++) {
    v ^= d[i];
    for (int j = 0; j < 8; j++)
      v = (v >> 1) ^ ((v & 1) ? 0xedb88320u : 0);
  }
  return ~v;
}
static void store(uint8_t *p, uint32_t x) {
  for (int i = 0; i < 4; i++)
    p[i] = (uint8_t)(x >> (i * 8));
}
static uint32_t load(const uint8_t *p) {
  uint32_t x = 0;
  for (int i = 0; i < 4; i++)
    x |= (uint32_t)p[i] << (i * 8);
  return x;
}
uint32_t latest(const Ring *r, uint8_t *payload) {
  uint32_t best = 0;
  for (int i = 0; i < SLOTS; i++) {
    const uint8_t *s = r->data[i];
    if (s[0] != 0xa5 || crc(s + 1, 4 + PAYLOAD) != load(s + 5 + PAYLOAD))
      continue;
    uint32_t gen = load(s + 1);
    if (gen > best) {
      best = gen;
      if (payload)
        memcpy(payload, s + 5, PAYLOAD);
    }
  }
  return best;
}
bool append(Ring *r, const uint8_t *payload, unsigned writes) {
  if (!payload)
    return false;
  uint32_t gen = latest(r, NULL);
  if (gen == UINT32_MAX)
    return false;
  uint8_t raw[SLOT] = {0};
  store(raw + 1, gen + 1);
  memcpy(raw + 5, payload, PAYLOAD);
  store(raw + 5 + PAYLOAD, crc(raw + 1, PAYLOAD + 4));
  uint8_t *slot = r->data[gen % SLOTS];
  for (unsigned i = 0; i < SLOT; i++) {
    if (!writes)
      return false;
    slot[i] = raw[i];
    writes--;
  }
  if (!writes)
    return false;
  slot[0] = 0xa5;
  return true;
}
