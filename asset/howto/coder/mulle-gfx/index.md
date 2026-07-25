<!-- keywords: geometry, path, bitmap, layout, quadtree, color -->
# mulle-gfx

Use this umbrella topic when you are touching the exported `#include <mulle-gfx/mulle-gfx.h>` surface and need the local rules that span geometry, paths, bitmaps/colors, and manual layout/spatial lookup.

## Understand first

```bash
mulle-sde code search CAQuadraticBezierMake
mulle-sde code search CGPathMoveToPoint
mulle-sde code search CGBitmapConvert
mulle-sde code search MulleLayoutAddToRow
mulle-sde code search mulle_quadtree_insert
mulle-sde code search CATweenEaseOutQuadratic
mulle-sde api apropos bitmap path layout quadtree color easing
```

## Local references

- `README.md`
- `asset/dox/TOC.md`
- `src/mulle-gfx.h`
- `src/mulle-geometry/CGGeometry.h`
- `src/mulle-geometry/CAQuadratic.h`
- `src/mulle-geometry/CACubic.h`
- `src/mulle-geometry/CAAngle.h`
- `src/mulle-path/CGPath.h`
- `src/mulle-bitmap/CGBitmap.h`
- `src/mulle-frame/CGFrame.h`
- `src/mulle-color/CGColor.h`
- `src/mulle-hexcolor/CGHexColor.h`
- `src/mulle-layout/MulleLayout.h`
- `src/mulle-layout/MulleGrid.h`
- `src/mulle-quadtree/mulle-quadtree.h`
- `test/README.md`
- `test/10-first/hello.c`
- `test/80-package/main.c`

## Main local surfaces

| When you are... | Start with | Local rule |
| --- | --- | --- |
| doing scalar or point math, easing, or angle/rotation work | `src/mulle-geometry/CGGeometry.h`, `src/mulle-geometry/CAQuadratic.h`, `src/mulle-geometry/CACubic.h`, `src/mulle-geometry/CAAngle.h` | Geometry is screen-oriented (Y-down, CW positive). `CAAngle` origin is east; `CARotation` origin is north. Predefined Penner easing functions in `CACubic.h`. |
| authoring reusable vector shapes | `src/mulle-path/CGPath.h` | Treat holes as explicit subpaths; solids are the default. |
| moving pixel buffers or color values around | `src/mulle-bitmap/CGBitmap.h`, `src/mulle-frame/CGFrame.h`, `src/mulle-color/CGColor.h` | Pixel sizes are integer/pixel based, stride is bytes, and conversion allocates fresh storage. |
| packing rectangles into rows or grids | `src/mulle-layout/MulleLayout.h`, `src/mulle-layout/MulleGrid.h` | Layout is manual packing, not a constraint solver. |
| indexing rectangles for hit-testing | `src/mulle-quadtree/mulle-quadtree.h` | Quadtree payload lifetime stays with the caller. |

## Local workflow

- Start from the family header, then keep the final consumer include at `#include <mulle-gfx/mulle-gfx.h>` as shown in `test/10-first/hello.c` and `test/80-package/main.c`.
- Prefer the explicit, newer entry points called out in headers: `CGPathAddArcWithCenter` over the older arc variants, `CGBitmapInfoMake...` plus `CGBitmapMake` for bitmap setup, `MulleLayoutAddToRowWithOverflow` when row wrapping is acceptable.
- Treat `mulle-frame`, `mulle-color`, and `mulle-hexcolor` as helpers around the bitmap/geometry core, not as separate rendering systems.

## Verify

- `test/10-first/hello.c` is the minimal umbrella-include smoke test.
- `test/80-package/main.c` is the only checked example that touches a concrete public type (`CAQuadraticBezier`).
- `test/README.md` documents the expected `mulle-sde test` and `mulle-sde test run <testfile>` workflow.
