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
```

Comparison: the names feel CoreGraphics-like, but the fill convention is local: clockwise is the default solid winding, and holes are explicit.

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
