# Contributing

Run `bash verify.sh` before proposing changes. Include a minimal reproducer for each behavioral fix. Update [checks.c](checks.c) and describe the effect on memory use and running time.

Assumes ordered, individually atomic byte writes. This is a storage simulation rather than a flash driver. At least two slots are required. Generation wraparound is rejected.
