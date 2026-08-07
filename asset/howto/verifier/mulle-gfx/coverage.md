<!-- keywords: baseline, smoke, package, gaps, cmake -->
# Coverage

## Current checked coverage

| Surface | Local evidence | What it really proves |
| --- | --- | --- |
| umbrella include/link smoke | `test/10-first/hello.c`, `test/10-first/hello.stdout` | `#include <mulle-gfx/mulle-gfx.h>` still compiles, links, and runs a trivial program. |
| package consumer smoke | `test/80-package/CMakeLists.txt`, `test/80-package/run-test`, `test/80-package/main.c` | A consumer-style CMake build can reach one concrete exported geometry symbol through the package path. |
| geometry/path semantics | `mulle-gfx/mulle-geometry/CGGeometry.h`, `mulle-gfx/mulle-path/CGPath.h` | In this repo, most verification is still header-contract based, not demo/test based. |
| bitmap/frame/color/hexcolor semantics | `mulle-gfx/mulle-bitmap/CGBitmap.h`, `mulle-gfx/mulle-frame/CGFrame.h`, `mulle-gfx/mulle-color/CGColor.h`, `mulle-gfx/mulle-hexcolor/CGHexColor.h` | No observed dedicated semantic test coverage here. |
| layout/grid/quadtree semantics | `mulle-gfx/mulle-layout/MulleLayout.h`, `mulle-gfx/mulle-layout/MulleGrid.h`, `mulle-gfx/mulle-quadtree/mulle-quadtree.h` | Mostly header-driven verification. |
| fparray export | `mulle-gfx/mulle-fparray/mulle-fparray.h`, `mulle-gfx/mulle-gfx.h` | Exported from the umbrella, but no observed dedicated smoke test or example uses it. |

## Practical workflow

```bash
mulle-sde test
mulle-sde test run test/10-first/hello.c
mulle-sde test run test/80-package/main.c
mulle-sde test rerun
```

- Run the full suite first so you can separate a new regression from the repo's current baseline.
- If configure fails in `cmake/InstallCMakeInclude.cmake`, record that as a package/CMake blocker before making claims about runtime graphics coverage.
- Use `test/10-first/hello.c` for umbrella smoke and `test/80-package/main.c` for the only observed typed-symbol/package smoke.
- For touched families without direct tests, cite the exact public header you used as the verification oracle.

## Coverage pitfalls

- `test/10-first/hello.c` prints a fixed string; a pass there says nothing about geometry math, path fill, layout packing, or color handling.
- `test/80-package/CMakeLists.txt` uses `add_subdirectory` with the local source tree, so it is a packaging smoke test, not a full installed-prefix consumer test.
- The suite currently may stop before exercising any changed API because of the existing CMake configure failure.
- Do not overclaim coverage for `mulle-fparray`, color/frame helpers, layout/grid, or quadtree code unless you added or ran a focused test for that family.
