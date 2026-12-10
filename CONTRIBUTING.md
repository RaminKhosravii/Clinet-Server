# Contributing

1. Fork the repository and create a focused feature or fix branch.
2. Keep changes scoped and document non-obvious design decisions.
3. Add or update tests for behavior changes.
4. Build with CMake and run CTest before opening a pull request.
5. Describe the change, validation performed, and known limitations in the pull request.

## Code expectations
- Maintain C++17 compatibility.
- Prefer RAII and explicit ownership for operating-system resources.
- Validate network input and handle expected failures.
- Do not commit secrets, credentials, generated build output, or unrelated dependencies.
- Update the protocol documentation when changing wire behavior.

## Local validation
```bash
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```
