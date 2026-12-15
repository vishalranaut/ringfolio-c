# Persistence

## Goal

Recover recent telemetry following a torn write.

## Decision

Write little-endian generation numbers and payloads into fixed-size circular slots. Invalidate the destination first, compute a CRC over its new contents and publish the commit marker last. Recover by scanning for the highest complete generation. A byte budget models power loss after any write.

## Constraints

Assumes ordered, individually atomic byte writes. This simulates storage in memory. At least two slots are required. Generation wraparound is rejected.

## Verification

Simulate power loss at successive byte boundaries. Read back the newest complete payload after each interruption. Run [the checks](../checks.c) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
