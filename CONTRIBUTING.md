# Contributing

1. Create a focused feature branch.
2. Keep implementation compatible with C++17.
3. Preserve atomicity of rate-limit decisions.
4. Add or update tests when behavior changes.
5. Document Redis dependencies and failure semantics.
6. Do not commit secrets, build outputs, or benchmark result files.

Before opening a pull request, configure and build with CMake, run CTest, and run the concurrency demo when Redis is available. For synchronization changes, use ThreadSanitizer where supported.

A pull request should explain the change, motivation, tests run, Redis requirements, and concurrency implications.
