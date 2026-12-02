# agent-bench

Small C++17 project used to compare coding agents. Header-only code in `include/`, GoogleTest tests in `tests/`.

## Build and test

```
cmake -S . -B build
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
```

GoogleTest is fetched by CMake on the first configure (needs internet once).

## Rules

- Keep changes minimal and focused on the task.
- Never weaken or delete existing tests to make them pass.
- Always build and run the full test suite before saying a task is done.
