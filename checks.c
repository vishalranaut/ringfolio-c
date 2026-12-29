#include "engine.h"
#include <assert.h>
#include <string.h>
int main() {
  Ring ring = {0};
  uint8_t v[PAYLOAD], out[PAYLOAD];
  assert(latest(&ring, out) == 0);
  for (unsigned i = 1; i < 100; i++) {
    memset(v, i, sizeof v);
    for (unsigned cut = 0; cut <= SLOT; cut++) {
      Ring test = ring;
      assert(!append(&test, v, cut));
      assert(latest(&test, out) == i - 1);
      if (i > 1)
        assert(out[0] == i - 1);
    }
    assert(append(&ring, v, SLOT + 1));
    assert(latest(&ring, out) == i && !memcmp(out, v, PAYLOAD));
  }
  ring.data[98 % SLOTS][8] ^= 1;
  assert(latest(&ring, out) == 98);

  // Replace the corrupted newest slot. A torn retry must preserve the
  // older payload, and the next successful append must be recoverable.
  memset(v, 17, sizeof v);
  assert(!append(&ring, v, SLOT));
  assert(latest(&ring, out) == 98 && out[0] == 98);
  assert(append(&ring, v, SLOT + 1));
  assert(latest(&ring, out) == 99 && !memcmp(out, v, PAYLOAD));
  Ring saved = ring;
  assert(!append(&ring, NULL, SLOT + 1));
  assert(!memcmp(&ring, &saved, sizeof ring));
  return 0;
}
