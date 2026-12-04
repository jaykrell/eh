This repository is some exception handling tests.

Specifically we observed on Windows/ARM64, longjmp and C++ exceptions skipping __finally blocks.
These simple reduced tests do not reproduce the behavior however.
We will have to look at the failing cases and debug or reduce them.