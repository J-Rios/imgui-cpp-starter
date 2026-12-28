# Tests

This directory contains the unit tests of the functional core (`src/core`).

The tests use no external test framework and link only the `core` library, so
they build and run without Dear ImGui, SDL, GLFW or OpenGL.

Build and run only the core and its tests:

```bash
cmake -S . -B build/core -DBUILD_UI=OFF -DCMAKE_BUILD_TYPE=Debug
cmake --build build/core
ctest --test-dir build/core --output-on-failure
```

In a full build (with the UI), the tests are built too and `ctest --test-dir <build_dir>` runs them.
