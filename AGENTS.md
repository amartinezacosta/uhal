# Repository guidance

## Project shape

- This is a C library/package named `uchal`, configured with CMake 3.16 or newer.
- Public headers are under `include/` and are installed directly.
- `src/` is currently empty; implementation-facing work should start from the public header abstractions unless the project structure is expanded intentionally.
- The main GPIO abstraction is `uhal_gpio_t` plus `uhal_gpio_fnc_t` in `include/uhal_gpio.h`. Status values come from `uhal_status_t` in `include/uhal.h`.
- `include/uhal_assert.h` provides the `DEBUG`-only `UHAL_ASSERT` macro. Define `uhal_assert_hook(const char *file, int line)` in test or platform code when assertion handling is enabled.

## Build and test

- Configure and build the library/package: `cmake -S . -B build && cmake --build build`
- For test builds, use `cmake -S . -B build -DUCHAL_BUILD_TESTS=ON && cmake --build build && ctest --test-dir build --output-on-failure`
- Tests fetch Unity v2.6.0 with CMake `FetchContent`; the first test configure may therefore require network access.
- Keep the build directory out of source edits. CMake and test-generated files belong in `build/`.

## Conventions

- Preserve CMake's C-only configuration and avoid introducing a language or package dependency unless required.
- Public API names use the `uhal_*` prefix. Match names and types in `include/` exactly; do not restore older `gpio_uchal_*` names without an intentional compatibility change.
- Keep GPIO operations as virtual function dispatch through `uhal_gpio_fnc_t`; implementations provide behavior through `init`, `set_output`, `get_input`, and `toggle` callbacks.
- Use `const` and `const *` consistently for callback tables and object pointers, following existing header style.
- Keep public headers self-contained and retain include guards. Minimize platform-specific dependencies.
- Add or update Unity tests alongside public API changes. Test callback tables and status propagation, not only happy-path return values.

## Known state and pitfalls

- The current test in `tests/gpio_uchal_tests.c` refers to obsolete `gpio_uchal_*` types and functions and is not aligned with `include/uhal_gpio.h`. Treat it as needing migration, not as proof of the current API.
- `uhal_gpio_get_input` and `gpio_uchal_toggle` have mismatched names: the public wrapper for input is `gpio_uchal_get_input`, while the API prefix should remain `uhal_*`. Verify and standardize this before adding implementation code.
- `UHAL_ASSERT` in `uhal_assert.h` calls `uhal_assert_hook` with `(file, line)`, but the current test's hook signature is not declared in the header and has reversed argument names. Define platform behavior explicitly rather than copying the stale test signature.
- This package currently exposes headers and package metadata only. Do not assume a `uchal` library target exists or that CMake links the project automatically; the current target is not defined in the root `CMakeLists.txt`.
- CMake test support is disabled by default through `UCHAL_BUILD_TESTS=OFF`.
