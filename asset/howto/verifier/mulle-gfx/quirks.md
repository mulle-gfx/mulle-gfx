<!-- keywords: shallow-coverage, screen-coordinates, stride, null-rect, world-rect -->
# Quirks

## Coverage reality

- The repo ships only two observed checked repros: `test/10-first/hello.c` and `test/80-package/main.c`.
- `test/10-first/hello.c` only checks umbrella include/link and expected stdout.
- `test/80-package/main.c` only checks that a concrete exported geometry symbol (`CAQuadraticBezier`) survives the package surface.
- Current `mulle-sde test` baseline fails earlier, in CMake configure, at `cmake/InstallCMakeInclude.cmake` included from `CMakeLists.txt`; do not confuse that with a graphics-family regression.
- `mulle-gfx/mulle-fparray/mulle-fparray.h`, `mulle-gfx/mulle-color/CGColor.h`, `mulle-gfx/mulle-hexcolor/CGHexColor.h`, `mulle-gfx/mulle-frame/CGFrame.h`, `mulle-gfx/mulle-layout/MulleLayout.h`, and `mulle-gfx/mulle-quadtree/mulle-quadtree.h` have little or no dedicated observed test coverage here.

## Geometry and path contracts

- `mulle-gfx/mulle-geometry/CGGeometry.h` and `mulle-gfx/mulle-path/CGPath.h` use screen coordinates: Y increases downward.
- Positive `CARotation` is clockwise.
- `CGPathFillStyleSolid` is the default; `CGPathSetSubpathFillStyle` is for holes only.
- A hole must follow `CGPathCloseSubpath`; open holes are invalid.
- `CGPathContainsFillPoint` uses non-zero winding with inclusive boundaries, so edge points count as inside.
- Prefer verifying arc changes through `CGPathAddArcWithCenter`; the header explicitly treats the angle-based variant as easier to misuse.

## Bitmap, frame, and color contracts

- In `mulle-gfx/mulle-bitmap/CGBitmap.h`, `size` is in pixels and `stride` is in bytes.
- `struct CGBitmap` only frees `bytes` when `allocator` is non-`NULL`; `CGBitmapMake(..., NULL)` is a non-owning wrapper.
- `CGBitmapConvert` allocates fresh storage; it is not an in-place rewrite.
- Flipped-Y bugs are often encoding-selection bugs (`CGBitmapEncodingFlipY...`) rather than geometry bugs.
- `mulle-gfx/mulle-frame/CGFrame.h` derives `pixelRatio` from framebuffer width over frame width.
- `mulle-gfx/mulle-color/CGColor.h` and `mulle-gfx/mulle-hexcolor/CGHexColor.h` assert normalized `0..1` float inputs.
- `CGHexColor` packs bytes as `RRGGBBAA`.

## Layout, grid, and quadtree contracts

- `mulle-gfx/mulle-layout/MulleLayout.h` merges adjacent margins by maximum, not sum.
- `MulleLayoutAddToRow` returning `CGRectNull` means "does not fit"; wrapping requires a new row or the explicit overflow variant.
- Initial layout margins are inset into the outer rect, while item margins stay outside the item rects.
- `mulle-gfx/mulle-layout/MulleGrid.h` invalidates a bad grid by setting `canvas` to `CGRectNull`.
- `mulle-gfx/mulle-quadtree/mulle-quadtree.h` is not thread-safe.
- Quadtree payload lifetime is caller-owned, duplicates are not filtered, and insert returns `0` for rects outside the world rect.
