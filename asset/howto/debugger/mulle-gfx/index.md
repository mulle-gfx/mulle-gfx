<!-- keywords: include, geometry, path, bitmap, layout, quadtree -->
# mulle-gfx

Cross-family bug? Check geometry/path, bitmap/color, layout/quadtree.

Use this topic when a bug crosses the exported `#include <mulle-gfx/mulle-gfx.h>` surface and you need the local failure signals for geometry/path, bitmap/frame/color, or layout/quadtree code.

## Understand first

```bash
mulle-sde code search mulle_gfx_get_version
mulle-sde code search CAQuadraticBezierMake
mulle-sde code search CGPathAddArcWithCenter
mulle-sde code search CGBitmapConvert
mulle-sde code search MulleLayoutAddToRow
mulle-sde code search mulle_quadtree_insert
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
- `test/README.md`
- `test/10-first/hello.c`
- `test/80-package/main.c`

## Main local surfaces

| When you are debugging... | Start with | Local rule |
| --- | --- | --- |
| umbrella include, version, or link smoke | `mulle-gfx/mulle-gfx.h`, `test/10-first/hello.c`, `test/80-package/main.c` | The checked tests are shallow: one include/link smoke test and one typed `CAQuadraticBezier` smoke test. |
| geometry math or path fill/interpolation | `mulle-gfx/mulle-geometry/CGGeometry.h`, `mulle-gfx/mulle-path/CGPath.h` | Coordinates are screen-style Y-down, positive rotation is clockwise, and holes are explicit closed subpaths only. |
| bitmap/frame/color mismatches | `mulle-gfx/mulle-bitmap/CGBitmap.h`, `mulle-gfx/mulle-frame/CGFrame.h`, `mulle-gfx/mulle-color/CGColor.h`, `mulle-gfx/mulle-hexcolor/CGHexColor.h` | Sizes are pixels, stride is bytes, conversion allocates, pixel ratio comes from framebuffer-vs-frame size, and float colors assert on `0..1`. |
| row/grid packing or hit-testing | `mulle-gfx/mulle-layout/MulleLayout.h`, `mulle-gfx/mulle-layout/MulleGrid.h`, `mulle-gfx/mulle-quadtree/mulle-quadtree.h` | `CGRectNull` is the local failure sentinel for layout/grid setup, and quadtree payload/world-rect correctness stays with the caller. |

## Local workflow

- Reproduce with `test/10-first/hello.c` first when you are unsure whether the break is packaging, include order, or a family-specific semantic bug.
- If the umbrella include is fine, jump straight to the public family header. In this repo many debugger-relevant contracts live in header comments and inline asserts, not in broad test coverage.
- Use `mulle-sde code search` to jump from the public symbol to the implementation only after the header rule still leaves the failure ambiguous.
- Report the failure in the library's own terms: screen coordinates, subpath fill style, pixels vs bytes, `CGRectNull`, world rect, allocator ownership.

## Verify / report

- `test/10-first/hello.c` verifies the exported umbrella include and link path.
- `test/80-package/main.c` verifies that a concrete exported geometry type still compiles through the package surface.
- `test/README.md` is the local test runner contract: use `mulle-sde test run <testfile>` for a focused repro and `mulle-sde test rerun` after a fix.
