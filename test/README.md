# Vendored constituent tests

This directory carries the behavioral tests of the amalgamated constituent
projects so that a plain CMake checkout can exercise the combined library with
`ctest`, without requiring mulle-sde.

## Layout

```
test/<constituent>/<...>/<name>.c
```

The tree is **not** flattened. `default.*` support files and `.skip.*` markers
apply to everything in the directory they live in, and test basenames are only
unique within a directory (for example several constituents have a `rotate.c`).

The files are snapshots. The canonical source for every test is the owning
constituent project; fix a test there and re-vendor it here.

## Re-vendoring

`test/amalgamate-tests.sh` copies the test trees of all amalgamated
constituents. Provenance is tracked by the meta-repo commit and tags, not by a
`VENDORED` manifest. The constituent repositories are siblings of this
repository (the usual mulle-gfx meta-repo layout):

```sh
test/amalgamate-tests.sh
test/amalgamate-tests.sh /path/to/mulle-gfx
MULLE_GFX_CONSTITUENT_ROOTS=/a:/b test/amalgamate-tests.sh
test/amalgamate-tests.sh --dry-run
```

By default it searches `<this repo>/../..`. It aborts before deleting anything
if a constituent repository cannot be found (pass `--allow-missing` to skip
those). The amalgamated constituents `mulle-frame` and `mulle-hexcolor` have no
test tree and are not listed.

The script skips a handful of tests that cannot be vendored as-is; see
`SKIP_TESTS` in the script. It also skips every test that includes
`mulle-testallocator` (see below).

## Running

The suite is off by default, so that building the amalgamation as a mulle-sde
dependency does not build it. Opt in explicitly, and never as an
`add_subdirectory()` subproject (the tests are then not registered):

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Each `.c` file becomes one CTest test, named by its path relative to `test/`.
Tests are compiled and linked against the `mulle-gfx` target (plus `m`,
`pthread`, `dl` and `rt` where needed).

Every test runs in a private copy of its directory under the build tree, so
tests that create, chmod or delete files next to themselves do not mutate the
vendored snapshot. Tests in `*multithreaded*`/`*stress*` directories are
registered `RUN_SERIAL` because their output depends on thread scheduling.

## Support files

This mirrors the `mulle-test` conventions that `mulle-sde test` uses. See
`cmake/RunConstituentTest.cmake` for the exact behaviour.

| File | Meaning |
|------|---------|
| `<name>.stdout` | expected standard output |
| `<name>.stderr` | expected standard error, whitespace-insensitive |
| `<name>.errors` | each line is a pattern that must appear on stderr; its presence means a non-zero exit is expected |
| `<name>.stdin` | fed to the test's standard input |
| `<name>.args` | arguments, one per line (`#` comments allowed) |
| `<name>.environment` | `export KEY=VALUE` / `KEY=VALUE` lines |
| `<name>.cat` | script that massages the actual output before comparing |
| `<name>.diff` | script that compares expected and actual itself |
| `<name>.skip` / `.skip.<platform>` / `.skip.<platform>.<arch>` | do not register the test |
| `no-mulle-test[.<platform>]` | do not register any test in the directory |

`<name>` may be replaced by `default` to share a support file with the whole
directory. Platform (`linux`, `darwin`, `windows`) and architecture variants
are preferred when present, e.g. `<name>.stdout.darwin`.

Whitespace-only differences in stdout are reported as a warning but do not fail
the test; this matches `mulle-test`'s default
(`MULLE_TEST_WHITESPACE_DIFFERENCES=warn`).

## Not vendored

- **mulle-testallocator dependency.** Tests that include
  `<mulle-testallocator/mulle-testallocator.h>` are skipped; mulle-testallocator
  is deliberately not part of the amalgamation.
- **CMake-driven test directories.** A test subdirectory that carries its own
  `CMakeLists.txt` (for example `mulle-atinit/test/20-dynamic`) is a CMake
  project, not a single-source test, and is skipped at configure time.
- **Compile-failure tests.** A test with a `<name>.ccdiag` companion is meant
  to fail compilation; the driver does not implement compiler-diagnostic
  matching, so those are skipped at configure time.
- **Individual incompatible tests.** A few tests are layout-, revision- or
  toolchain-dependent; they are listed with reasons in `SKIP_TESTS` in
  `amalgamate-tests.sh`.
