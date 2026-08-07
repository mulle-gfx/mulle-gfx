<!-- keywords: geometry, path, bitmap, layout, quadtree, frame -->
# Patterns

## Geometry and envelope-include smoke use

- Use the umbrella header in consumers, then reach for the constituent types directly.
- `test/80-package/main.c` is the local shape for a minimal typed include test.

```c
#include <mulle-gfx/mulle-gfx.h>

CAQuadraticBezier   quadratic;

quadratic = CAQuadraticBezierMake( CGPointMake( 0, 0),
                                   CGPointMake( 0.5, 0.5),
                                   CGPointMake( 1.0, 1.0));
```

## Build paths as explicit subpaths

- Start every contour with `CGPathMoveToPoint`.
- Close a contour before marking it as a hole.
- Prefer `CGPathAddArcWithCenter`; the header and implementation treat it as the easier, preferred arc API.
- Call `CGPathFixWindingDirectionsIfNeeded` before any fill query.

```c
CGMutablePathRef   path;

path = CGPathCreateMutable();

CGPathMoveToPoint( path, CGPointMake( 0, 0));
CGPathAddLineToPoint( path, CGPointMake( 40, 0));
CGPathAddLineToPoint( path, CGPointMake( 40, 40));
CGPathAddLineToPoint( path, CGPointMake( 0, 40));
CGPathCloseSubpath( path);

CGPathAddArcWithCenter( path,
                        CGPointMake( 20, 20),
                        8.0f,
                        CARadiansToAngle( 0.0f),
                        1.0f);
CGPathCloseSubpath( path);
CGPathSetSubpathFillStyle( path, CGPathFillStyleHole);

// required before CGPathContainsFillPoint
CGPathFixWindingDirectionsIfNeeded( path);
```

Comparison: the names feel CoreGraphics-like, but the fill convention is local: clockwise is the default solid winding, and holes are explicit. Fill queries require a winding-fix pass first.

## Wrap pixel buffers with info first

- Construct `CGBitmapInfo` first, then wrap or allocate bytes.
- Ask `CGBitmapNeedsConversion` before calling `CGBitmapConvert`; conversion returns a newly allocated bitmap.
- Use `CGColor` for float RGBA work and `CGHexColor` when you need packed RGBA constants or name-based lookup.

```c
struct CGBitmapInfo   srcInfo;
struct CGBitmap       srcImage;
struct CGBitmap       rgbaImage;
CGColor               tint;

srcInfo   = CGBitmapInfoMakeWHRGBABytes( 64, 64);
srcImage  = CGBitmapMake( pixels, srcInfo, NULL);
tint      = CGColorMakeWithHexColor( CGHexColorMakeWithRGBA( 1.0f, 0.0f, 0.0f, 1.0f));

if( CGBitmapNeedsConversion( srcImage, CGBitmapInfoMakeWH( 128, 128, 0, CGBitmapEncodingRGBABytes)))
   rgbaImage = CGBitmapConvert( srcImage,
                                CGBitmapInfoMakeWH( 128, 128, 0, CGBitmapEncodingRGBABytes),
                                NULL);
```

## Manipulate colors via HSBA, render as RGBA

- `CGColor` is a value type (16-byte struct), not a pointer. Copy by assignment, not by reference.
- All component values are in the `[0,1]` float range; the `Make` functions assert on out-of-range input.
- Use named color functions (`CGColorMakeRed()`, `CGColorMakeWhite()`, etc.) in `mulle-gfx/mulle-color/CGColorConstants.h` for readability.
- Use `CGColorDim` / `CGColorLighten` / `CGColorDesaturate` for HSBA adjustments. These operate in HSBA space internally but accept and return RGBA.

```c
CGColor   base;
CGColor   result;

base   = CGColorMakeRed();
result = CGColorDesaturate( base, 0.5f);       // half saturation
result = CGColorDim( base, 0.3f);               // darker
result = CGColorSuggestTextColor( base);         // black or white
```

## Interpolate colors additive

- Use `CGColorInterpolateAdditive` to get a `CGColorDiff`, then accumulate across frames with `CGColorAddDiff`.
- HSBA interpolation wraps hue correctly via `CGHSBAComponentsPrepareForInterpolation`.

```c
CGColor       current;
CGColor       start, end;
CGColorDiff   diff;

current = start;
diff    = CGColorInterpolateAdditive( start, end, 0.5);
current = CGColorAddDiff( current, diff);
```

## Use easing functions for animation

- `CATweenFunction` is a function pointer `CGFloat (*)(struct CACubic *q, CGFloat t)`.
- Predefined Penner-style functions live in `mulle-gfx/mulle-geometry/CACubic.h`.
- Pass `NULL` for the `CACubic` parameter when using the fixed-parameter variants.

```c
CGFloat   t;

t = CATweenEaseOutQuadratic( NULL, 0.25);
t = CATweenEaseInOutCubic( NULL, 0.5);
t = CATweenEaseInBounce( NULL, 0.75);
```

## Use frame helpers when pixel ratio matters

- `CGWindowInfoSFMake` and `CGFrameInfoSFMake` are the short path when you have a logical frame and a framebuffer size.
- Keep geometry in `CGRect`/`CGSize`, but framebuffer dimensions in `CGPixelSize`.

```c
struct CGFrameInfo   frameInfo;

frameInfo = CGFrameInfoSFMake( CGRectMake( 0, 0, 320, 200),
                               CGPixelSizeMake( 640, 400),
                               1.0f);
```

## Pack rows first, grids second

- Use `MulleLayout` when you already know item sizes and want sequential row packing.
- Use `MulleGrid` when rows, columns, or item size are under-specified and should be derived.

```c
struct MulleLayout   layout;
CGRect               rect;

MulleLayoutInit( &layout,
                 CGRectMake( 0, 0, 320, 200),
                 MulleEdgeInsetsMake( 8, 8, 8, 8));

rect = MulleLayoutAddToRowWithOverflow( &layout,
                                        CGSizeMake( 80, 24),
                                        MulleEdgeInsetsMake( 4, 4, 4, 4));
```

```c
struct MulleGrid   grid;

MulleGridInit( &grid,
               CGRectMake( 0, 0, 320, 200),
               MulleEdgeInsetsMake( 8, 8, 8, 8),
               CGSizeMake( 0, 24),
               0,
               4,
               CGSizeMake( 8, 8));

if( MulleGridConstruct( &grid, 10, NULL))
   rect = MulleGridGetItemRectAtIndex( &grid, 0);
```

## Use the quadtree for rectangle queries, not ownership

- Create it with an explicit world rect.
- Insert rect/payload pairs, then query by point or intersecting rect.
- Keep payload storage alive outside the tree.

```c
struct mulle_quadtree   *tree;

tree = mulle_quadtree_create( CGRectMake( 0, 0, 1024, 1024),
                              3,
                              100,
                              NULL);

mulle_quadtree_insert( tree, CGRectMake( 10, 10, 40, 20), payload);
mulle_quadtree_find_point( tree, CGPointMake( 20, 20), callback, context);
```
