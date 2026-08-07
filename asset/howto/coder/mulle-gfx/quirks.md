<!-- keywords: winding, screen-coordinates, ownership, margins, payload -->
# Quirks

## Geometry and path conventions

- `mulle-gfx/mulle-path/CGPath.h` and `mulle-gfx/mulle-geometry/CGGeometry.h` assume screen coordinates: Y grows downward, and positive rotation is clockwise.
- `CGPathFillStyleSolid` is the default; only mark holes explicitly.
- A hole is only valid after `CGPathCloseSubpath`. `CGPathSetSubpathFillStyle` asserts if you try to use it on an open contour.
- `CGPathAddArcWithCenter` starts by moving to the computed start point, so treat it as a fresh subpath builder, not as a tangent continuation helper.
- `mulle-gfx/mulle-path/CGPoint+WindingNumber.c` uses non-zero winding with inclusive boundaries; points on the boundary count as inside.
- `CGPathContainsFillPoint` silently returns wrong results unless you call `CGPathFixWindingDirectionsIfNeeded` first.
- `CGRectGetMaxX` and `CGRectGetMaxY` return the first point **outside** the rectangle, not the last point inside. See the ascii diagrams in `mulle-gfx/mulle-geometry/CGGeometry.h`.
- `CGRectIntersectsRect` returns false for adjacent rectangles (zero-width/height intersection does not count). See the comment at `mulle-gfx/mulle-geometry/CGGeometry.h:1190`.
- Never pass NaN values to any `Make` function; all assert on NaN via `assert(!isnan(...))`.

## Bitmap, frame, and color ownership rules

- `struct CGBitmap` frees `bytes` only when `allocator` is non-`NULL`; `CGBitmapMake( ..., NULL)` wraps external storage.
- `CGBitmapConvert` always returns freshly allocated storage on success. Do not call it as an in-place converter.
- `CGBitmapInfo.size` is in pixels, `stride` is in bytes, and the accessors operate on pixel coordinates, not raw byte offsets.
- `mulle-gfx/mulle-bitmap/CGBitmap.h` calls out `CGBitmapEncodingRGBABytes` and `CGBitmapEncodingFlipYRGBABytes` as the main encodings; exotic formats exist, but the common path is RGBA.
- `CGColorMake...` and `CGHexColorMake...` assert normalized 0..1 float components. `CGHexColor` packs RGBA in byte order `RRGGBBAA`.
- `CGColor` is a value type (16-byte `struct NVGcolor`), not a pointer. Always copy by assignment, never by reference.
- `CAAngle` origin is at EAST (0 = 3 o'clock). `CARotation` origin is at NORTH (0 = 12 o'clock). Do not assume they share the same zero direction.

## Layout and grid rules

- `MulleLayout` margins are outside item rects, but the layout's initial margins are inset into the outer canvas.
- Adjacent row-item margins are merged by maximum, not summed; the code intentionally does not mimic Yoga's additive margin behavior.
- `MulleLayoutAddToRow` returns `CGRectNull` when the item does not fit. Use `MulleLayoutNewRow` or `MulleLayoutAddToRowWithOverflow` instead of assuming implicit wrapping.
- Reverse layout is not a separate algorithm; it swaps horizontal margins and mirrors the final rect in the original canvas.
- `MulleGridConstruct` can derive missing rows, columns, or item size, but it marks the grid invalid by setting `canvas` to `CGRectNull` if the combination cannot be verified.

## Quadtree limits

- `mulle-gfx/mulle-quadtree/mulle-quadtree.h` is explicit: operations are not thread-safe.
- Duplicate payload/rect entries are not filtered.
- Payload lifetime is caller-owned; the tree stores raw pointers.
- Large `max_levels` hurt insertion speed when many rectangles overlap; the header recommends `3` levels and `100` points per node as sane defaults.
- Inserts return `0` when the rect does not intersect the tree bounds, so treat world-rect setup as part of the data contract.

## Coverage reality

- There are no rich demos in this repo; the checked examples are the smoke tests in `test/10-first/hello.c` and `test/80-package/main.c`.
- For path, layout, bitmap, and quadtree work, the public headers and their comments are the real local source of truth.
