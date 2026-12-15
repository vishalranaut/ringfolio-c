# ringfolio-c

Recover recent telemetry following a torn write.

Write little-endian generation numbers and payloads into fixed-size circular slots. Invalidate the destination first, compute a CRC over its new contents and publish the commit marker last. Recover by scanning for the highest complete generation. A byte budget models power loss after any write.

## Run the checks

Use GCC with C17 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.c) · [Full test suite](checks.c) · [Design decision](docs/design.md)

Simulate power loss at successive byte boundaries. Read back the newest complete payload after each interruption. The following example is the full contents of `checks.c`.

```c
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
  return 0;
}
```

## Limits

Assumes ordered, individually atomic byte writes. This simulates storage in memory. At least two slots are required. Generation wraparound is rejected.

## Further work

Rotate by wear. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
