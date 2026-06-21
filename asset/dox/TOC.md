# mulle-gfx Library Documentation for AI
<!-- Keywords: graphics, geometry, bitmap, amalgamation, 2D, layout, quadtree -->

## 1. Introduction & Purpose

**mulle-gfx** is an amalgamation library that combines several graphics-related C libraries from the mulle-gfx project family into a single, unified library. The primary purpose is to improve compilation speed and simplify linking by consolidating approximately two dozen individual graphics-focused projects into one library file. The library provides comprehensive 2D graphics functionality including geometry primitives, bitmap handling, path manipulation, spatial indexing, and rectangle layouting. It excludes `mulle-color` which requires special treatment. This is a foundational graphics library that depends on `mulle-core` for basic infrastructure.

**Key Features:**
* Faster compilation than individual component libraries
* Single library file for easier distribution and linking
* Unified header inclusion via `#include <mulle-gfx/mulle-gfx.h>`
* Comprehensive 2D graphics primitives (points, sizes, rectangles, vectors)
* Bitmap creation, manipulation, and format conversion with STB integration
* Vector path system with curves and arcs
* Spatial indexing via quadtree for efficient rectangle queries
* Manual rectangle layout system for UI positioning
* Float/point array utilities for efficient data handling

## 2. Key Concepts & Design Philosophy

**Amalgamation Architecture**: mulle-gfx is an amalgamation of multiple specialized libraries, meaning all constituent libraries' code is combined into a single compilation unit. This reduces compilation overhead while maintaining the logical separation of concerns. Each component retains its own header files and namespace but is compiled and linked as one library.

**Core Graphics Compatibility**: The library draws heavy inspiration from Apple's Core Graphics (CG) API, using familiar naming conventions like `CGPoint`, `CGSize`, `CGRect`, `CGBitmap`, and `CGPath`. This design makes it familiar to developers with iOS/macOS experience while remaining pure C.

**Screen Coordinate System**: The library uses screen coordinates where Y increases downward (not upward like mathematical coordinates). This is standard for UI frameworks and display systems, affecting rotations, angles, and winding calculations.

**Explicit Memory Management**: The library follows mulle-sde conventions with explicit allocator parameters. Structs support both stack allocation (with `_init`/`_done` functions) and heap allocation (with `_create`/`_destroy` functions). NULL allocators indicate static/non-owned memory.

**Separation of Concerns**: The constituent libraries are organized by functionality:
* **mulle-geometry**: Core 2D geometric types and math operations
* **mulle-bitmap**: Pixel buffer management and image I/O
* **mulle-frame**: Integration of geometry with bitmaps
* **mulle-path**: Vector paths with curves and arcs
* **mulle-layout**: Rectangle positioning in rows/columns
* **mulle-quadtree**: Spatial indexing for rectangle collision detection
* **mulle-fparray**: Float/point array utilities
* **mulle-hexcolor**: Hex color parsing

**Integer vs Float Precision**: The library distinguishes between integer-based pixel coordinates (`CGPixelPoint`, `CGPixelSize`) for bitmap operations and float-based geometric coordinates (`CGPoint`, `CGSize`) for mathematical transformations.

## 3. Core API & Data Structures

### 3.1. `mulle-geometry` - Core Geometric Primitives

The geometry subsystem provides the foundational 2D types and operations.

#### Core Types

**`CGFloat`**: typedef for `float`, the base numeric type for all geometry operations. Includes utility functions for clamping, projection, and randomization.

**`CGPoint`**: Represents a 2D point with `x` and `y` coordinates.
- `CGPointMake(x, y)`: Create a point
- `CGPointZero`, `CGPointNull`: Constants
- `CGPointAdd()`, `CGPointSubtract()`, `CGPointScale()`: Arithmetic operations
- `CGPointDistanceToPoint()`: Distance calculation
- `CGPointEqualToPoint()`: Comparison

**`CGSize`**: Represents 2D dimensions with `width` and `height`.
- `CGSizeMake(w, h)`: Create a size
- `CGSizeZero`: Constant
- `CGSizeEqualToSize()`: Comparison
- `CGSizeGetArea()`: Calculate area
- `CGSizeGetAspectRatio()`: Get width/height ratio

**`CGVector`**: Represents a 2D vector with `dx` and `dy` components.
- `CGVectorMake(dx, dy)`: Create a vector
- `CGVectorMakeWithRadians()`, `CGVectorMakeWithAngle()`: Create from angle
- `CGVectorLength()`, `CGVectorSquaredLength()`: Magnitude calculation
- `CGVectorDotProduct()`: Dot product
- `CGVectorScale()`: Scalar multiplication

**`CGRect`**: Represents an axis-aligned rectangle with `origin` (CGPoint) and `size` (CGSize).
- `CGRectMake(x, y, w, h)`: Create a rectangle
- `CGRectZero`, `CGRectNull`, `CGRectInfinite`: Constants
- Getters: `CGRectGetMinX()`, `CGRectGetMaxX()`, `CGRectGetMidX()`, etc.
- `CGRectGetWidth()`, `CGRectGetHeight()`: Dimensions
- `CGRectGetCenterPoint()`: Get center
- `CGRectGetCornerPoint()`: Get corner by direction

#### Geometric Operations

**Rectangle Queries:**
- `CGRectContainsPoint()`: Test if point is inside rectangle
- `CGRectContainsRect()`: Test if rectangle fully contains another
- `CGRectIntersectsRect()`: Test if rectangles overlap
- `CGRectIsEmpty()`: Check if rectangle has zero area
- `CGRectEqualToRect()`: Compare rectangles

**Rectangle Manipulation:**
- `CGRectInset()`: Shrink rectangle by dx/dy
- `CGRectExtrude()`: Grow rectangle by dx/dy
- `CGRectOffset()`: Move rectangle by dx/dy
- `CGRectExpand()`: Expand in specific directions
- `CGRectStandardize()`: Convert negative widths/heights to positive
- `CGRectIntegral()`: Round to integer boundaries

**Set Operations:**
- `CGRectIntersection()`: Compute overlapping region
- `CGRectUnion()`: Compute bounding box of two rectangles
- `CGRectEnclosePoint()`: Extend rectangle to include a point

**Polygon Operations:**
- `CGPolygonClipAgainstEdge()`: Clip polygon against a line (Sutherland-Hodgman)
- `CGPolygonBoundingBox()`: Compute bounding rectangle
- `CGPolygon4ClipAgainstPolygon4()`: Clip 4-point polygon against another

#### Advanced Geometry Types

**`CAAngle`**: Represents angles in radians, with conversion utilities.
- `CADegreesToAngle()`, `CARadiansToAngle()`: Conversions
- `CARotation`: Normalized rotation (0.0 to 1.0 for full circle)
- `CADirection`: Enum for cardinal directions (Top, Bottom, Left, Right)

**`CGAffineTransform`**: 2D transformation matrix for rotations, scaling, and translations.

**Circle/Arc Types:**
- `CACircle`: Circle with center and radius
- `CAPolarPoint`: Polar coordinates (angle and radius)
- `CAQuadratic`, `CACubic`: Bezier curve representations

### 3.2. `mulle-bitmap` - Bitmap and Image Handling

The bitmap subsystem manages pixel buffers and image I/O.

#### Core Bitmap Types

**`CGPixelPoint`**: Integer-based pixel position with `x` and `y` (`NSInteger`).
- `CGPixelPointMake(x, y)`: Create pixel coordinate
- Used for precise pixel addressing in bitmaps

**`CGPixelSize`**: Integer-based pixel dimensions with `width` and `height`.
- `CGPixelSizeMake(w, h)`: Create pixel size
- Represents bitmap dimensions in pixels

**`CGPixelRect`**: Integer-based pixel rectangle.
- `CGPixelRectMake(x, y, w, h)`: Create pixel rectangle
- Used for defining bitmap regions

**`CGBitmapEncoding`**: Describes pixel format and layout.
- Encoding constants:
  - `CGBitmapEncodingRGBABytes`: 4-byte RGBA (most common)
  - `CGBitmapEncodingFlipYRGBABytes`: Vertically flipped RGBA
  - `CGBitmapEncodingRGBBytes`: 3-byte RGB
  - `CGBitmapEncodingMonochromeBytes`: 1-byte grayscale
  - Float variants: `CGBitmapEncodingRGBAFloats`, etc.
- Query functions:
  - `CGBitmapEncodingGetPixelSize()`: Bytes per pixel
  - `CGBitmapEncodingGetNumberOfColorComponents()`: Color channels (1, 3, or 4)
  - `CGBitmapEncodingHasAlpha()`: Check for alpha channel
  - `CGBitmapEncodingIsFlipped()`: Check Y-flip status
  - `CGBitmapEncodingIsFP()`: Check if floating-point format

**`struct CGBitmapInfo`**: Describes bitmap layout without pixel data.
- Fields: `size` (CGPixelSize), `stride` (bytes per row), `encoding`
- `CGBitmapInfoMake()`: Create info structure
- `CGBitmapInfoGetAllocationLength()`: Calculate total memory needed
- `CGBitmapInfoGetLineLength()`: Calculate bytes per row
- `CGBitmapInfoGetByteOffset()`: Calculate byte offset for pixel coordinate

**`struct CGBitmap`**: Complete bitmap with pixel data.
- Fields: `bytes` (void*), `info` (CGBitmapInfo), `allocator`
- Lifecycle:
  - `CGBitmapMake()`: Create bitmap from existing buffer
  - `CGBitmapInit()`: Initialize bitmap structure
  - `CGBitmapDone()`: Free bitmap memory (if allocator is set)
  - `_CGBitmapDone()`: No-NULL-check variant
- Accessors:
  - `CGBitmapGetSize()`: Get pixel dimensions
  - `CGBitmapGetEncoding()`: Get pixel format
  - `CGBitmapGetBytes()`: Get raw pixel buffer
  - `CGBitmapGetWidth()`, `CGBitmapGetHeight()`: Dimensions
  - `CGBitmapGetStride()`: Bytes per row
  - `CGBitmapGetLineBytes()`: Get pointer to row
  - `CGBitmapGetPixelBytes()`: Get pointer to specific pixel

#### Bitmap Operations

**Conversion and Copying:**
- `CGBitmapConvert()`: Convert between formats and/or resize
- `CGBitmapCopy()`: Duplicate bitmap
- `CGBitmapNeedsConversion()`: Check if conversion is needed
- Uses STB image resize library internally

**Image I/O (via STB):**
- `CGBitmap+STBImage.h`: Loading images (PNG, JPEG, BMP, etc.)
- `CGBitmap+BMP.h`: BMP format support
- Includes `stb_image.h` and `stb_image_resize2.h`

**Pixel Access:**
- `_CGBitmapGetPixelRGBAFloatComponents()`: Read pixel as RGBA float[4]
- `CGBitmapColorAverage1x1AtPoint()`: Sample color at fractional coordinates

### 3.3. `mulle-path` - Vector Path System

The path subsystem provides 2D vector graphics capabilities.

#### `CGPath` Structure

**Path Commands**: Paths are sequences of commands stored as float arrays.
- `CGPathMoveCommand`: Start new subpath
- `CGPathLineCommand`: Line to point
- `CGPathQuadCommand`: Quadratic Bezier curve
- `CGPathBezierCommand`: Cubic Bezier curve
- `CGPathCircleSegmentCommand`: Arc segment
- `CGPathCloseSubpathCommand`: Close current subpath
- `CGPathFillStyleCommand`: Mark subpath as hole or solid

**Fill Styles**:
- `CGPathFillStyleSolid`: Clockwise winding (default)
- `CGPathFillStyleHole`: Counterclockwise winding (for holes)
- Uses non-zero winding rule

**Key Concepts**:
- Screen coordinates (Y-down)
- Positive rotation is clockwise
- Paths support nested shapes with holes
- Geometry is rewound when needed for proper fill
- Compatible with NanoVG rendering

**Path Lifecycle** (details not fully visible in headers, but typical pattern):
- Create, add commands, set fill styles
- Query bounding box and length (cached)
- Interpolation support for animation

### 3.4. `mulle-layout` - Rectangle Layout System

Manual row-based layout for positioning rectangles.

#### `struct MulleLayout`

The layout state structure for incremental rectangle placement.
- Fields: `originalRect`, `originalMargins`, `rect`, `margins`, `reverse`
- Lifecycle:
  - `MulleLayoutInit()`: Start layout in rectangle with initial margins
  - `MulleLayoutInitReverse()`: Start layout with right-to-left flow
  - `MulleLayoutDone()`: Cleanup (currently no-op, future-proofed)

**Core Concepts**:
- Rectangles are added left-to-right within rows
- Rows are stacked top-to-bottom
- Margins are merged (larger margin wins, not summed)
- Returns `CGRectNull` when item doesn't fit in current row

**Layout Operations**:
- `MulleLayoutAddToRow()`: Add rectangle to current row
  - Parameters: `size`, `margins` (outside rect)
  - Returns: Positioned CGRect, or CGRectNull if doesn't fit
- `MulleLayoutAddToRowWithOverflow()`: Add even if it doesn't fit
- `MulleLayoutNewRow()`: Move to next row
- `MulleLayoutAddRowWithHeight()`: Add full-width row of specific height

**Query Functions**:
- `MulleLayoutGetContentRect()`: Get total content area
- `MulleLayoutGetRowContentRect()`: Get current row's used area
- `MulleLayoutGetRemainingRowContentRect()`: Get current row's remaining space
- `MulleLayoutIsEmptyRow()`: Check if row has any items

**`MulleEdgeInsets`**: Margins around rectangles.
- Fields: `top`, `left`, `bottom`, `right`
- `MulleEdgeInsetsMake()`: Create insets
- `MulleEdgeInsetsInsetRect()`: Apply insets to rectangle

### 3.5. `mulle-quadtree` - Spatial Indexing

Efficient rectangle storage and querying.

#### `struct mulle_quadtree`

Opaque quadtree structure for spatial partitioning.

**Lifecycle**:
- `mulle_quadtree_create()`: Create quadtree
  - Parameters: `rect` (world bounds), `max_levels`, `max_points_per_node`, `allocator`
  - Returns: Pointer to quadtree or NULL
  - Recommended defaults: `max_levels=3`, `max_points_per_node=100`
- `mulle_quadtree_destroy()`: Free quadtree memory
- `mulle_quadtree_reset()`: Clear and reuse with new bounds

**Insertion and Removal**:
- `mulle_quadtree_insert()`: Add rectangle with payload
  - Parameters: `tree`, `rect`, `payload` (void*)
  - Returns: 1 if inserted, 0 if outside world bounds
  - No duplicate checking
- `mulle_quadtree_remove_payload()`: Remove by payload and rect
  - Returns: Number of rectangles removed
- `mulle_quadtree_change_payload()`: Update payload for existing entry
  - Returns: Number changed

**Queries**:
- `mulle_quadtree_find_point()`: Find rectangles containing point
  - Calls callback for each match
  - Returns: Count of matches
- `mulle_quadtree_find_intersecting_rect()`: Find intersecting rectangles
  - Calls callback for each intersection
  - Returns: Count of intersections
- `mulle_quadtree_walk()`: Visit all rectangles
  - Returns: Total rectangle count
- `mulle_quadtree_count()`: Get total rectangle count (uses walk with NULL callback)

**Callback Type**:
- `typedef void (*mulle_quadtree_callback)(CGRect rect, void* payload, void* context)`
- Called for each matching rectangle

**Debugging**:
- `mulle_quadtree_dump()`: Print tree structure to FILE*

**Performance Notes**:
- Not thread-safe
- High `max_levels` can severely impact insertion speed when many rectangles overlap
- Splits nodes when exceeding `max_points_per_node`
- Stops splitting at `max_levels`

### 3.6. `mulle-fparray` - Float/Point Array Utilities

Utility functions for managing arrays of floats and points. (Headers indicate auto-generated provide system; specific API not detailed in viewed headers.)

### 3.7. `mulle-hexcolor` - Hex Color Parsing

Utilities for parsing hexadecimal color strings. (Specific API not detailed in viewed headers.)

### 3.8. `mulle-frame` - Geometry-Bitmap Integration

Bridge between `mulle-geometry` and `mulle-bitmap`. (Specific API not detailed in viewed headers, but likely provides operations combining CGRect with CGBitmap.)

## 4. Performance Characteristics

**Geometric Operations**:
- Most CGRect, CGPoint, CGSize operations are O(1) inline functions
- No dynamic allocation for basic geometry types
- Struct copying is efficient on modern compilers (passed in registers)

**Bitmap Operations**:
- Pixel access: O(1) via stride calculations
- Conversion/resizing: O(width × height) using STB algorithms
- Line access: O(1) pointer arithmetic
- Memory layout: Tightly packed, cache-friendly

**Path Operations**:
- Command storage: Flat float arrays for cache locality
- Bounding box: Cached after computation
- Length calculation: Cached
- Not thread-safe (mutable by design)

**Quadtree Performance**:
- Insertion: O(log n) average, O(max_levels) worst case
- Point query: O(log n + k) where k is result count
- Intersection query: O(log n + k)
- Space complexity: O(n)
- Large `max_levels` degrades performance significantly with overlapping rectangles
- Not thread-safe

**Layout Operations**:
- All operations are O(1)
- No dynamic allocation
- Stack-allocable state structure
- Not thread-safe (single-user state machine)

**Thread Safety**:
- **None of these structures are thread-safe**
- Designed for single-threaded use
- External synchronization required for concurrent access

## 5. AI Usage Recommendations & Patterns

### Best Practices

**Memory Management**:
- Always pass explicit allocators to creation functions
- Use NULL allocator for static/stack-allocated memory
- Prefer stack allocation with `_init`/`_done` for temporary objects
- Use heap allocation with `_create`/`_destroy` for long-lived objects
- Always call `_done` or `_destroy` to free resources

**Naming Conventions**:
- Functions with `_` prefix don't check for NULL parameters (faster but unsafe)
- Functions without `_` prefix are NULL-safe
- Use `_` variants inside performance-critical loops when you've already validated pointers
- Use non-`_` variants at API boundaries or with user input

**Coordinate Systems**:
- Remember Y increases downward in screen coordinates
- Positive rotations are clockwise (opposite of math convention)
- Use `CGRectStandardize()` before operations that assume positive width/height
- Integer pixel coordinates for bitmap operations, float coordinates for geometry

**Bitmap Handling**:
- Check encoding compatibility before operations
- Use `CGBitmapNeedsConversion()` before costly conversions
- RGBA bytes encoding is most common and best supported
- Stride may exceed `width * pixel_size` (respect padding)

**Layout Usage**:
- Initialize layout once per frame/region
- Call `MulleLayoutNewRow()` when `MulleLayoutAddToRow()` returns `CGRectNull`
- Query remaining space before attempting to add items
- Use `MulleEdgeInsets` for consistent spacing

**Quadtree Usage**:
- Choose conservative `max_levels` (3-5) to avoid performance degradation
- Larger `max_points_per_node` (100-200) works well for typical use cases
- Rectangle payloads must remain valid during quadtree lifetime
- Use `mulle_quadtree_reset()` instead of destroy/create for reuse

### Common Pitfalls

**Geometry Errors**:
- Don't forget `CGRectStandardize()` before operations assuming positive dimensions
- `CGRectGetMaxX()` and `CGRectGetMaxY()` return first point **outside** rectangle
- `CGRectIntersectsRect()` returns false for adjacent rectangles (by design)
- Never pass NaN values to `Make()` functions (will assert)

**Bitmap Mistakes**:
- Don't access pixels beyond `info.size` dimensions
- Don't assume stride equals `width * pixel_size` (may have padding)
- Don't mix encodings without conversion
- Don't forget to free bitmap memory (check `allocator` field)

**Path Considerations**:
- Every subpath must start with `CGPathMoveCommand`
- Fill style and close commands don't add geometry
- Winding direction matters for fill operations
- Holes must be explicitly marked with `CGPathFillStyleHole`

**Layout Mistakes**:
- Don't reuse `MulleLayout` without re-initializing
- Don't add to row after receiving `CGRectNull` (call `MulleLayoutNewRow()` first)
- Remember margins are **outside** the rectangle, not inside
- Margins are merged (max wins), not summed

**Quadtree Issues**:
- Rectangles outside world bounds are rejected silently (check return value)
- No automatic duplicate prevention (application's responsibility)
- Removal requires both rect and payload match (optimization, not API design)
- Very high `max_levels` kills performance with overlapping rects

### Idiomatic Usage

**Geometry Transformations**:
```c
// Preferred: Use inline accessors
CGFloat centerX = CGRectGetMidX( rect);
CGPoint center  = CGRectGetCenterPoint( rect);

// Not: Direct field access
// CGFloat centerX = rect.origin.x + rect.size.width / 2.0f;  // Less idiomatic
```

**Safe Pointer Usage**:
```c
// At API boundaries (unknown pointer validity)
MulleLayoutDone( layout);  // NULL-safe

// In tight loops (pointer already validated)
_MulleLayoutDone( layout);  // Faster, no NULL check
```

**Resource Cleanup Pattern**:
```c
struct mulle_allocator   *allocator;
struct CGBitmap          bitmap;

allocator = mulle_allocator_get_stdlib();
bitmap    = CGBitmapConvert( srcBitmap, dstInfo, allocator);
// ... use bitmap ...
CGBitmapDone( bitmap);  // Frees if allocator is set
```

## 6. Integration Examples

### Example 1: Basic Geometry Operations

```c
#include <mulle-gfx/mulle-gfx.h>

void   calculate_layout_bounds( void)
{
   CGRect     container;
   CGRect     item1;
   CGRect     item2;
   CGRect     union_rect;
   CGFloat    distance;

   // Create container rectangle
   container = CGRectMake( 0, 0, 800, 600);

   // Position items within container
   item1 = CGRectMake( 50, 50, 200, 150);
   item2 = CGRectMake( 300, 50, 200, 150);

   // Check containment
   if( CGRectContainsRect( container, item1))
      printf( "Item 1 fits in container\n");

   // Get bounding box of both items
   union_rect = CGRectUnion( item1, item2);

   // Calculate distance between centers
   distance = CGPointDistanceToPoint( CGRectGetCenterPoint( item1),
                                      CGRectGetCenterPoint( item2));

   printf( "Distance between centers: %.2f\n", distance);
}
```

### Example 2: Bitmap Creation and Pixel Access

```c
#include <mulle-gfx/mulle-gfx.h>
#include <stdio.h>

struct CGBitmap   create_test_pattern( NSInteger width, NSInteger height)
{
   struct mulle_allocator   *allocator;
   struct CGBitmapInfo      info;
   struct CGBitmap          bitmap;
   uint8_t                  *pixels;
   NSInteger                x;
   NSInteger                y;
   size_t                   offset;

   allocator = mulle_allocator_get_stdlib();

   // Create bitmap info for RGBA bytes
   info = CGBitmapInfoMakeWHRGBABytes( width, height);

   // Allocate pixel buffer
   pixels = mulle_allocator_malloc( allocator, 
                                    CGBitmapInfoGetAllocationLength( info));

   // Create bitmap structure
   bitmap = CGBitmapMake( pixels, info, allocator);

   // Fill with checkerboard pattern
   for( y = 0; y < height; y++)
   {
      for( x = 0; x < width; x++)
      {
         offset = y * info.stride + x * 4;

         pixels[ offset + 0] = ((x / 32) ^ (y / 32)) & 1 ? 255 : 0;  // R
         pixels[ offset + 1] = 0;                                     // G
         pixels[ offset + 2] = 0;                                     // B
         pixels[ offset + 3] = 255;                                   // A
      }
   }

   return( bitmap);
}

void   cleanup_bitmap( struct CGBitmap bitmap)
{
   CGBitmapDone( bitmap);  // Frees memory via allocator
}
```

### Example 3: Quadtree Spatial Queries

```c
#include <mulle-gfx/mulle-gfx.h>
#include <stdio.h>

struct collision_context
{
   int   count;
};

void   collision_callback( CGRect rect, void *payload, void *context)
{
   struct collision_context   *ctx;

   ctx = (struct collision_context *) context;
   ctx->count++;

   printf( "Found collision with object %p at (%.1f, %.1f)\n",
           payload, rect.origin.x, rect.origin.y);
}

void   spatial_query_example( void)
{
   struct mulle_allocator       *allocator;
   struct mulle_quadtree        *tree;
   CGRect                       world;
   CGRect                       objects[ 5];
   CGPoint                      query_point;
   struct collision_context     ctx;
   int                          i;

   allocator = mulle_allocator_get_stdlib();

   // Create world bounds
   world = CGRectMake( 0, 0, 1000, 1000);

   // Create quadtree
   tree = mulle_quadtree_create( world, 3, 100, allocator);

   // Insert some rectangles with payload pointers
   objects[ 0] = CGRectMake( 100, 100, 50, 50);
   objects[ 1] = CGRectMake( 200, 200, 50, 50);
   objects[ 2] = CGRectMake( 150, 150, 50, 50);
   objects[ 3] = CGRectMake( 500, 500, 100, 100);
   objects[ 4] = CGRectMake( 110, 110, 30, 30);  // Overlaps object 0

   for( i = 0; i < 5; i++)
      mulle_quadtree_insert( tree, objects[ i], &objects[ i]);

   // Query point
   query_point = CGPointMake( 120, 120);

   ctx.count = 0;
   mulle_quadtree_find_point( tree, query_point, collision_callback, &ctx);

   printf( "Found %d objects at point (%.1f, %.1f)\n",
           ctx.count, query_point.x, query_point.y);

   // Cleanup
   mulle_quadtree_destroy( tree);
}
```

### Example 4: Rectangle Layout System

```c
#include <mulle-gfx/mulle-gfx.h>
#include <stdio.h>

void   layout_button_row( void)
{
   struct MulleLayout   layout;
   CGRect               container;
   MulleEdgeInsets      container_insets;
   MulleEdgeInsets      button_margins;
   CGSize               button_size;
   CGRect               button_rect;
   int                  i;

   // Define container with margins
   container        = CGRectMake( 0, 0, 400, 300);
   container_insets = MulleEdgeInsetsMake( 10, 10, 10, 10);

   // Initialize layout
   MulleLayoutInit( &layout, container, container_insets);

   // Button properties
   button_size    = CGSizeMake( 80, 30);
   button_margins = MulleEdgeInsetsMake( 5, 5, 5, 5);

   // Add buttons to row
   for( i = 0; i < 10; i++)
   {
      button_rect = MulleLayoutAddToRow( &layout, button_size, button_margins);

      if( CGRectIsNull( button_rect))
      {
         // Doesn't fit, start new row
         MulleLayoutNewRow( &layout);
         button_rect = MulleLayoutAddToRow( &layout, button_size, button_margins);
      }

      if( ! CGRectIsNull( button_rect))
      {
         printf( "Button %d: (%.1f, %.1f, %.1f, %.1f)\n", i,
                 button_rect.origin.x, button_rect.origin.y,
                 button_rect.size.width, button_rect.size.height);
      }
   }

   // Cleanup
   MulleLayoutDone( &layout);
}
```

### Example 5: Bitmap Format Conversion

```c
#include <mulle-gfx/mulle-gfx.h>

struct CGBitmap   convert_to_rgba( struct CGBitmap src)
{
   struct mulle_allocator   *allocator;
   struct CGBitmapInfo      dst_info;
   struct CGBitmap          dst;

   allocator = mulle_allocator_get_stdlib();

   // Create target info for RGBA bytes
   dst_info = CGBitmapInfoMakeWHRGBABytes( CGBitmapGetWidth( src),
                                           CGBitmapGetHeight( src));

   // Check if conversion is needed
   if( ! CGBitmapNeedsConversion( src, dst_info))
   {
      // Already in correct format, just copy
      return( CGBitmapCopy( src, allocator));
   }

   // Convert to RGBA bytes
   dst = CGBitmapConvert( src, dst_info, allocator);

   if( CGBitmapIsNull( dst))
   {
      fprintf( stderr, "Bitmap conversion failed\n");
      return( CGBitmapNull);
   }

   return( dst);
}
```

## 7. Dependencies

**Direct mulle-sde Dependencies:**
- `mulle-core`: Foundational C library providing allocators, buffers, threads, and core utilities
- `math` (OS library): Standard math library for floating-point operations (sin, cos, sqrt, etc.)

**Constituent Libraries** (amalgamated, not external dependencies):
- `mulle-bitmap`: Bitmap and pixel buffer management
- `mulle-frame`: Geometry-bitmap integration
- `mulle-geometry`: Core 2D geometric primitives
- `mulle-layout`: Rectangle layout system
- `mulle-quadtree`: Spatial indexing
- `mulle-fparray`: Float/point array utilities
- `mulle-hexcolor`: Hex color parsing
- `mulle-path`: Vector path system

**Third-Party Code** (embedded):
- `stb_image.h`: Image loading (public domain)
- `stb_image_resize2.h`: Image resizing (public domain)

**Position in Dependency Hierarchy:**
- Depends on: `mulle-core` (foundational layer)
- Depended on by: Higher-level graphics and UI frameworks
- Peer libraries: `mulle-color` (separate, not included in amalgamation)
