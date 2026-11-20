<!-- keywords: smoke-test, package-test, headers, contracts, cmake -->
# mulle-gfx

Verify the exported mulle-gfx surface, families, and CMake install path.

Use this topic when verifying changes that touch the exported `#include <mulle-gfx/mulle-gfx.h>` surface, one of its public families, or the package/CMake path that installs those headers.

## Understand first

```bash
mulle-sde code search '#include <mulle-gfx/mulle-gfx.h>'
mulle-sde code search CAQuadraticBezierMake
mulle-sde code search CGBitmapConvert
mulle-sde code search CGPathSetSubpathFillStyle
mulle-sde code search MulleLayoutAddToRow
mulle-sde code search mulle_quadtree_insert
mulle-sde api apropos geometry bitmap path layout quadtree color
```

## Local references

- `README.md`
- `asset/dox/TOC.md`
- `mulle-gfx/mulle-gfx.h`
- `mulle-gfx/mulle-geometry/CGGeometry.h`
- `mulle-gfx/mulle-path/CGPath.h`
- `mulle-gfx/mulle-bitmap/CGBitmap.h`
- `mulle-gfx/mulle-frame/CGFrame.h`
- `mulle-gfx/mulle-color/CGColor.h`
- `mulle-gfx/mulle-hexcolor/CGHexColor.h`
- `mulle-gfx/mulle-layout/MulleLayout.h`
- `mulle-gfx/mulle-layout/MulleGrid.h`
- `mulle-gfx/mulle-quadtree/mulle-quadtree.h`
- `mulle-gfx/mulle-fparray/mulle-fparray.h`
- `test/README.md`
- `test/10-first/hello.c`
- `test/10-first/hello.stdout`
- `test/80-package/main.c`
- `test/80-package/CMakeLists.txt`
- `test/80-package/run-test`
- `CMakeLists.txt`
- `cmake/InstallCMakeInclude.cmake`

## Main local verification surfaces

| When you are verifying... | Start with | Local rule |
| --- | --- | --- |
| umbrella include, version, or install/export breakage | `mulle-gfx/mulle-gfx.h`, `test/10-first/hello.c` | The public umbrella is a fan-in header plus version helpers; the checked smoke test only proves include/link, not graphics semantics. |
| geometry or path behavior | `mulle-gfx/mulle-geometry/CGGeometry.h`, `mulle-gfx/mulle-path/CGPath.h`, `test/80-package/main.c` | Screen coordinates are Y-down, positive rotation is clockwise, and hole handling is explicit closed-subpath metadata. |
| bitmap, frame, color, or hex color behavior | `mulle-gfx/mulle-bitmap/CGBitmap.h`, `mulle-gfx/mulle-frame/CGFrame.h`, `mulle-gfx/mulle-color/CGColor.h`, `mulle-gfx/mulle-hexcolor/CGHexColor.h` | Verify pixels vs bytes, flipped encodings, pixel-ratio derivation, and normalized `0..1` color preconditions before blaming rendering math. |
| layout, grid, or quadtree behavior | `mulle-gfx/mulle-layout/MulleLayout.h`, `mulle-gfx/mulle-layout/MulleGrid.h`, `mulle-gfx/mulle-quadtree/mulle-quadtree.h` | `CGRectNull` and `0` returns are deliberate failure sentinels; duplicates and payload lifetime stay with the caller. |
| export-only family coverage gaps | `mulle-gfx/mulle-fparray/mulle-fparray.h`, `mulle-gfx/mulle-gfx.h` | `mulle-fparray` is exported by the umbrella but has no observed dedicated test/demo here, so call out manual header-based verification if you touch it. |
| package/CMake regressions | `test/80-package/CMakeLists.txt`, `test/80-package/run-test`, `CMakeLists.txt`, `cmake/InstallCMakeInclude.cmake` | Current baseline under this repo fails during CMake configure because `cmake/InstallCMakeInclude.cmake` uses `add_custom_command(TARGET ... DEPENDS)`; separate that from graphics API regressions. |

## Local workflow

- Start with `mulle-sde test` for the suite-level signal, but treat today's CMake failure as a baseline packaging problem unless your change is in that path.
- Use `mulle-sde test run test/10-first/hello.c` for umbrella include/link smoke and `mulle-sde test run test/80-package/main.c` for the package-facing typed-symbol smoke.
- When a touched family has no focused test (`mulle-fparray`, most color/frame/layout cases), verify against the public header contract and say explicitly that coverage is header-driven rather than example-driven.

## Verify / report

- Say whether the failure is in the shared smoke tests, a family-specific contract, or the current package/CMake baseline.
- Report in local terms: screen coordinates, hole subpaths, pixels vs bytes, `CGRectNull`, quadtree world rect, allocator ownership, or package export.
- If the suite never reaches the changed API because configure fails first, say that directly instead of claiming runtime coverage.
