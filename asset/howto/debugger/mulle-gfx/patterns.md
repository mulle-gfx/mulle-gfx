<!-- keywords: smoke-test, winding, stride, pixel-ratio, rectnull, world-rect -->
# Patterns

## Separate packaging failures from family bugs first

- Start with the two checked smoke tests before assuming a deep graphics bug.
- `test/10-first/hello.c` is only an umbrella include/link probe.
- `test/80-package/main.c` is the smallest typed export probe.

```bash
mulle-sde test run test/10-first/hello.c
mulle-sde test run test/80-package/main.c
```

If the first passes and the second fails, inspect the exported family header from `mulle-gfx/mulle-gfx.h` before chasing build-system noise.

## Reduce path bugs to one closed contour

- Rebuild the repro around the `mulle-gfx/mulle-path/CGPath.h` contract: `CGPathMoveToPoint`, geometry commands, `CGPathCloseSubpath`, then `CGPathSetSubpathFillStyle` only for holes.
- When rotation, normals, or fill containment look mirrored, debug with the screen-coordinate assumption from `mulle-gfx/mulle-geometry/CGGeometry.h`: Y grows downward and positive rotation is clockwise.
- Prefer the path API the header calls out as easier to reason about: `CGPathAddArcWithCenter`.

```c
CGMutablePathRef   path;

path = CGPathCreateMutable();
CGPathMoveToPoint( path, CGPointMake( 0, 0));
CGPathAddLineToPoint( path, CGPointMake( 40, 0));
CGPathAddLineToPoint( path, CGPointMake( 40, 40));
CGPathAddLineToPoint( path, CGPointMake( 0, 40));
CGPathCloseSubpath( path);
```

When a fill bug disappears after removing `CGPathSetSubpathFillStyle`, the usual local mistake is that the contour was never closed or never needed to be marked as a hole at all.

## Inspect bitmap metadata before pixels

- Debug `struct CGBitmapInfo` first in `mulle-gfx/mulle-bitmap/CGBitmap.h`: width/height are pixels, stride is bytes, and `CGBitmapNeedsConversion` is the cheap gate before `CGBitmapConvert`.
- Treat `allocator == NULL` as borrowed storage; freeing only happens for owned bitmaps.
- For size mismatches, inspect `mulle-gfx/mulle-frame/CGFrame.h` alongside the bitmap: `CGWindowInfoSFMake` derives `pixelRatio` from framebuffer width versus frame width.
- For color corruption, check whether the input is float `CGColor` (`0..1` asserts) or packed `CGHexColor` (`RRGGBBAA`).

```c
struct CGBitmapInfo   info;
struct CGBitmapInfo   otherInfo;
struct CGBitmap       image;

info  = CGBitmapInfoMakeWHRGBABytes( 64, 64);
otherInfo = CGBitmapInfoMakeWH( 128, 128, 0, CGBitmapEncodingRGBABytes);
image = CGBitmapMake( pixels, info, NULL);

if( CGBitmapNeedsConversion( image, otherInfo))
   image = CGBitmapConvert( image, otherInfo, NULL);
```

If a converted image later double-frees or leaks, the first thing to check is whether the old and new bitmap ownership were treated the same.

## Treat `CGRectNull` and zero returns as contract failures

- `MulleLayoutAddToRow` in `mulle-gfx/mulle-layout/MulleLayout.h` returns `CGRectNull` when the item does not fit; move to a new row or switch to `MulleLayoutAddToRowWithOverflow` for the repro.
- `MulleGridConstruct` in `mulle-gfx/mulle-layout/MulleGrid.h` nulls `canvas` when the grid can not be derived and verified from the provided rows/columns/item size.
- `mulle_quadtree_insert` in `mulle-gfx/mulle-quadtree/mulle-quadtree.h` returns `0` when the rect does not intersect the world rect at all.

```c
rect = MulleLayoutAddToRow( &layout, size, margins);
if( CGRectIsNull( rect))
   MulleLayoutNewRow( &layout);
```

When quadtree queries look empty, debug the world rect and payload lifetime before debugging the callback.
