<!-- keywords: clockwise, hole, allocator, normalized, payload, thread-safe -->
# Quirks

## Coverage reality

- The repo does not ship rich demos. The checked repros are `test/10-first/hello.c` and `test/80-package/main.c`.
- For most real bugs, the public headers are the local source of truth; that is where the important comments, asserts, and sentinels live.

## Geometry and path conventions

- `src/mulle-geometry/CGGeometry.h` and `src/mulle-path/CGPath.h` use screen coordinates: Y increases downward.
- Positive `CARotation` is clockwise, not mathematical counterclockwise.
- `src/mulle-path/CGPath.h` makes solid fill the default. Only call `CGPathSetSubpathFillStyle` for holes.
- A hole must be a closed subpath. `CGPathCloseSubpath` has to happen before `CGPathSetSubpathFillStyle`.
- `CGPathAddArcWithCenter` is the preferred arc API. The header explicitly warns that the angle-based variants are easier to misuse.
- `CGPathContainsFillPoint` follows non-zero winding with inclusive boundaries, so points on the edge count as inside.

## Bitmap, frame, and color traps

- `src/mulle-bitmap/CGBitmap.h`: `size` is pixels, `stride` is bytes. Many bad reads come from mixing the two.
- `struct CGBitmap` frees `bytes` only when `allocator` is non-`NULL`; wrapping external storage with `CGBitmapMake(..., NULL)` is non-owning.
- `CGBitmapConvert` always returns fresh storage on success. It is not an in-place rewrite.
- The common bitmap encodings are `CGBitmapEncodingRGBABytes` and `CGBitmapEncodingFlipYRGBABytes`; flipped Y bugs often come from choosing the wrong one, not from geometry math.
- `src/mulle-frame/CGFrame.h` derives `pixelRatio` from framebuffer width over frame width. A bad frame/framebuffer pair will make every downstream size look wrong.
- `src/mulle-color/CGColor.h` and `src/mulle-hexcolor/CGHexColor.h` assert normalized float components in `0..1`.
- `CGHexColor` packs bytes as `RRGGBBAA`; confusing it with ARGB or ABGR gives believable but wrong colors.

## Layout, grid, and quadtree rules

- `src/mulle-layout/MulleLayout.h` keeps initial margins inside the outer rect, but item margins outside each item rect.
- Adjacent layout margins are merged by maximum, not added like Yoga.
- `MulleLayoutAddToRow` returning `CGRectNull` means "does not fit", not "bad math somewhere later".
- Reverse layout is not a separate algorithm; it swaps horizontal margins and mirrors the result.
- `src/mulle-layout/MulleGrid.h` sets `canvas` to `CGRectNull` when construction or verification fails. Always treat that as the first failure, not a later accessor result.
- `src/mulle-quadtree/mulle-quadtree.h` is not thread-safe.
- Quadtree payload lifetime is caller-owned, duplicates are not filtered, and `mulle_quadtree_insert` silently returns `0` for rectangles outside the world rect.
