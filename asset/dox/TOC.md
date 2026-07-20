# mulle-gfx Library Documentation for AI
<!-- Keywords: graphics, geometry, bitmap, color, path, layout, quadtree -->

## 1. Introduction & Purpose

**mulle-gfx** is an amalgamation library that combines several graphics-related C libraries from the mulle-gfx project family into a single, unified library. The primary purpose is to improve compilation speed and simplify linking by consolidating individual graphics-focused projects into one library file. The library provides comprehensive 2D graphics functionality including geometry primitives, bitmap handling, color management, path manipulation, spatial indexing, and rectangle layouting. It depends on `mulle-core` for basic infrastructure.

**Key Features:**
* Faster compilation than individual component libraries
* Single library file for easier distribution and linking
* Unified header inclusion via `#include <mulle-gfx/mulle-gfx.h>`
* Comprehensive 2D graphics primitives (points, sizes, rectangles, vectors, transforms)
* Bitmap creation, manipulation, and format conversion with STB integration
* Complete color system with RGBA, HSLA, HSVA, HSBA, OKLab, named colors, and interpolation
* Vector path system with curves, arcs, winding numbers, and interpolation
* Spatial indexing via quadtree for efficient rectangle queries
* Manual rectangle layout system for UI positioning
* Float/point array utilities for efficient data handling
* Easing functions (Penner-style) for animations

## 2. Key Concepts & Design Philosophy

**Amalgamation Architecture**: mulle-gfx is an amalgamation of multiple specialized libraries, meaning all constituent libraries' code is combined into a single compilation unit. This reduces compilation overhead while maintaining the logical separation of concerns. Each component retains its own header files and namespace but is compiled and linked as one library.

**Core Graphics Compatibility**: The library draws heavy inspiration from Apple's Core Graphics (CG) API, using familiar naming conventions like `CGPoint`, `CGSize`, `CGRect`, `CGBitmap`, `CGPath`, and `CGColor`. This design makes it familiar to developers with iOS/macOS experience while remaining pure C.

**Screen Coordinate System**: The library uses screen coordinates where Y increases downward (not upward like mathematical coordinates). This is standard for UI frameworks and display systems, affecting rotations, angles, and winding calculations.

**Explicit Memory Management**: The library follows mulle-sde conventions with explicit allocator parameters. Structs support both stack allocation (with `_init`/`_done` functions) and heap allocation (with `_create`/`_destroy` functions). NULL allocators indicate static/non-owned memory.

**Separation of Concerns**: The constituent libraries are organized by functionality:
* **mulle-geometry**: Core 2D geometric types and math operations
* **mulle-color**: Color creation, manipulation, interpolation, and named colors
* **mulle-bitmap**: Pixel buffer management and image I/O
* **mulle-frame**: Integration of geometry with bitmaps
* **mulle-path**: Vector paths with curves, arcs, and winding calculations
* **mulle-layout**: Rectangle positioning in rows/columns
* **mulle-quadtree**: Spatial indexing for rectangle collision detection
* **mulle-fparray**: Float/point array utilities
* **mulle-hexcolor**: Hex color parsing (used by mulle-color)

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
- `CGVectorMakeWithRadians()`, `CGVectorMakeWithAngle()`, `CGVectorMakeWithRotation()`: Create from angle/rotation
- `CGVectorLength()`, `CGVectorSquaredLength()`: Magnitude calculation
- `CGVectorDotProduct()`: Dot product
- `CGVectorScale()`: Scalar multiplication
- `CGVectorGetAngle()`, `CGVectorGetRotation()`: Extract angle/rotation

**`CGRange`**: Represents a float range with `minPosition` and `maxPosition`.
- `CGRangeMake(min, max)`: Create a range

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

#### Angle and Rotation System

**`CAAngle`**: typedef for `CGFloat`, normalized to `[0, 2π)`. Originates from east (3 o'clock), sweeps clockwise.
- `CAAngleToRadians()`: Convert to radians
- `CARadiansToAngle()`: Normalize and convert radians to angle
- `CAAngleAdd()`, `CAAngleSubtract()`: Arithmetic
- `CAAngleGetMidAngle()`: Midpoint between two angles
- `CAAngleGetRotationDirection()`: Get CW/CCW direction between two angles
- `CAAngleGetRotationTowardsAngle()`: Get rotation to reach target angle
- `CADegreesToAngle()`, `CAAngleToDegrees()`: Degree conversion
- `CAHourToAngle()`, `CAAngleToHour()`: Clock-hour conversion
- `CAAngleToSlope()`, `CASlopeToAngle()`: Slope conversion
- `CAAngleIsOpposingAngle()`: Check if angles are opposite hemispheres
- Compass constants: `CAAngleN`, `CAAngleNE`, `CAAngleE`, `CAAngleSE`, `CAAngleS`, `CAAngleSW`, `CAAngleW`, `CAAngleNW`
- Finer compass: `CAAngleNNE`, `CAAngleENE`, `CAAngleESE`, etc.

**`CARotation`**: typedef for `CGFloat`, value is fraction of full circle (0.0 to 1.0, where 1.0 = 360°). Originates from north (12 o'clock). Can be negative or exceed 1.0 for multi-turn rotations.
- `CARotationNormalize()`: Normalize to fractional part
- `CARotationAdd()`, `CARotationSubtract()`: Arithmetic
- `CARotationToAngle()`, `CAAngleToRotation()`: Angle conversion
- `CARotationToRadiansAsAngle()`: Convert with offset
- `CARotationToRadiansAsRotation()`: Convert without offset
- `CARotationGetRotationDirection()`: Get CW/CCW
- `CARotationIsOpposingRotation()`: Check hemisphere opposition
- `CADegreesToRotation()`, `CARotationToDegrees()`: Degree conversion
- `CAHourToRotation()`, `CARotationToHour()`: Hour conversion
- Turn helpers: `CARotationTurn45ClockWise()`, `CARotationTurn90ClockWise()`, etc.
- Direction constants: `CARotationN`, `CARotationNE`, `CARotationE`, `CARotationSE`, `CARotationS`, `CARotationSW`, `CARotationW`, `CARotationNW`
- Rotation amount constants: `CARotation45`, `CARotation90`, `CARotation180`, etc.

**`CARotationDirection`**: Enum for `CARotationDirectionClockWise` and `CARotationDirectionCounterClockWise`.

**`CADirection`**: Enum bitmask for cardinal directions (`CADirectionTop`, `CADirectionBottom`, `CADirectionLeft`, `CADirectionRight`).
- `CADirectionToRotation()`, `CARotationToDirection()`: Direction/rotation conversion
- `CADirectionToAngle()`, `CAAngleToDirection()`: Direction/angle conversion

#### Advanced Geometry Types

**`CAAffineTransform`**: NOT a struct but a 4-element `float` array (`CGFloat m[4]`). Represents a 2D affine transform as `{sx, sy, tx, ty}`.

**`CACubic`**: Cubic Bezier curve with 4 control values (for easing).
- `CACubicMake(p0, p1, p2, p3)`: Create cubic
- `CACubicInit()`: Initialize with range assertion
- `_CACubicGetValue()`: Evaluate at parameter t
- `CACubicGetValue()`: NULL-safe evaluate
- Predefined: `CACubicLinear`, `CACubicEaseInOut`, `CACubicEaseOut`, `CACubicEaseIn`

**`CACubicBezier`**: 2D cubic Bezier composed of `CACubic x` and `CACubic y`.
- `CACubicBezierMake(p0, p1, p2, p3)`: Create from CGPoints
- `CACubicBezierInit()`: Initialize
- `CACubicBezierGetPoint()`: Evaluate at parameter t

**`CATweenFunction`**: typedef for `CGFloat (*)(struct CACubic *q, CGFloat t)`. Penner-style easing functions:
- Quadratic: `CATweenEaseInQuadratic`, `CATweenEaseOutQuadratic`, `CATweenEaseInOutQuadratic`
- Cubic: `CATweenEaseInCubic`, `CATweenEaseOutCubic`, `CATweenEaseInOutCubic`
- Quartic: `CATweenEaseInQuartic`, `CATweenEaseOutQuartic`, `CATweenEaseInOutQuartic`
- Quintic: `CATweenEaseInQuintic`, `CATweenEaseOutQuintic`, `CATweenEaseInOutQuintic`
- Sine: `CATweenEaseInSine`, `CATweenEaseOutSine`, `CATweenEaseInOutSine`
- Exponential: `CATweenEaseInExponential`, `CATweenEaseOutExponential`, `CATweenEaseInOutExponential`
- Circular: `CATweenEaseInCircular`, `CATweenEaseOutCircular`, `CATweenEaseInOutCircular`
- Back: `CATweenEaseInBack`, `CATweenEaseOutBack`, `CATweenEaseInOutBack`
- Bounce: `CATweenEaseInBounce`, `CATweenEaseOutBounce`, `CATweenEaseInOutBounce`
- Elastic: `CATweenEaseInElastic`, `CATweenEaseOutElastic`, `CATweenEaseInOutElastic`

**`struct CAPose`**: Position + normal vector pair for animation interpolation.
- Fields: `position` (CGPoint), `normal` (CGVector)
- `CAPoseMake(x, y, dx, dy)`: Create
- `CAPoseMakeWithPositionAndRotation(position, rotation)`: Create from rotation
- `CAPoseMakeWithPositionAndNormal(position, normal)`: Create from normal
- `CAPoseGetPosition()`, `CAPoseGetNormal()`, `CAPoseGetRotation()`, `CAPoseGetAngle()`: Accessors
- Constants: `CAPoseZero`, `CAPoseNull`

**Circle/Arc Types:**
- `CACircle`: Circle with center and radius
- `CAPolarPoint`: Polar coordinates (angle and radius)
- `CAQuadratic`: Quadratic Bezier curve

### 3.2. `mulle-color` - Color Management

The color subsystem provides a complete color management system compatible with NanoVG. All color values are float RGBA in the [0,1] range.

#### Core Color Type

**`CGColor`**: Four-component float RGBA color. The struct layout is compatible with `NVGcolor`.
- Fields: `r`, `g`, `b`, `a` (float), or `rgba[4]` as a union

**Color Creation Functions (all static inline):**
- `CGColorMake(float r, float g, float b, float a)`: Create with asserts
- `CGColorMakeWithRGBA(float r, float g, float b, float a)`: Create RGBA
- `CGColorMakeWithRGB(float r, float g, float b)`: Create RGB (alpha=1)
- `CGColorMakeWithRGBAComponents(float rgba[4])`: Create from array
- `CGColorMakeWithRGBComponents(float rgb[3])`: Create from array (alpha=1)
- `CGColorMakeWithRGBABytes(unsigned char r, unsigned char g, unsigned char b, unsigned char a)`: From 0-255 bytes
- `CGColorMakeWithRGBBytes(unsigned char r, unsigned char g, unsigned char b)`: From bytes (alpha=255)
- `CGColorMakeWithRGBAByteComponents(unsigned char rgba[4])`: From byte array
- `CGColorMakeWithRGBByteComponents(unsigned char rgb[3])`: From byte array
- `CGColorMakeWithHexColor(CGHexColor color)`: From hex color value
- `CGHexColorMakeWithColor(CGColor color)`: Convert to hex color

**Color Creation from Color Spaces (some non-inline):**
- `CGColorMakeWithHSLA(float h, float s, float l, float a)`: HSLA to RGBA
- `CGColorMakeWithHSL(float h, float s, float l)`: HSL to RGB (alpha=1)
- `CGColorMakeWithHSLAComponents(float hsla[4])`: From HSLA array
- `CGColorMakeWithHSLComponents(float hsl[3])`: From HSL array
- `CGColorMakeWithHSVA(float h, float s, float v, float a)`: HSVA to RGBA
- `CGColorMakeWithHSV(float h, float s, float v)`: HSV to RGB (alpha=1)
- `CGColorMakeWithHSVAComponents(float hsva[4])`: From HSVA array
- `CGColorMakeWithHSVComponents(float hsv[3])`: From HSV array
- `CGColorMakeWithHSBA(float h, float s, float b, float a)`: HSBA to RGBA
- `CGColorMakeWithHSB(float h, float s, float b)`: HSB to RGB (alpha=1)
- `CGColorMakeWithHSBAComponents(float hsba[4])`: From HSBA array
- `CGColorMakeWithHSBComponents(float hsb[3])`: From HSB array
- `CGColorMakeWithOKLabComponents(float oklab[4])`: OKLab to RGBA
- `CGColorMakeWithOKLab(float l, float m, float s, float a)`: OKLab to RGBA
- `CGColorGetOKLabComponents(CGColor color, float lmsa[4])`: RGBA to OKLab

**Grayscale Creation:**
- `CGColorMakeWithGray(float gray)`: Grayscale with alpha=1
- `CGColorMakeWithGrayByte(unsigned char gray)`: From byte (alpha=255)
- `CGColorMakeWithGrayAlpha(float gray, float alpha)`: With explicit alpha
- `CGColorMakeWithGrayAlphaBytes(unsigned char gray, unsigned char alpha)`: Bytes with alpha
- `CGColorGetGray(CGColor color)`: Convert to grayscale (ITU-R BT.709 luma)

**Random Colors:**
- `CGColorMakeRandom(CGHexColor color, CGHexColor mask)`: Randomize unmasked bits
- `CGColorMakeRandomOpaque(void)`: Random fully opaque
- `CGColorMakeRandomHueOpaque(void)`: Random hue, full saturation
- `CGColorMakeRandomHueOpaqueMinMax(float min, float max)`: Random hue in range

**Color Queries:**
- `CGColorGetNumberOfComponents(CGColor color)`: Returns 4
- `CGColorGetRGBAComponents(CGColor color, float rgba[4])`: Extract components
- `CGColorGetAlpha(CGColor color)`: Get alpha
- `CGColorGetHexColor(CGColor color)`: Convert to hex
- `CGColorGetHSLAComponents(CGColor color, float hsla[4])`: Extract HSLA
- `CGColorGetHSVAComponents(CGColor color, float hsva[4])`: Extract HSVA
- `CGColorGetHSBAComponents(CGColor color, float hsba[4])`: Extract HSBA
- `CGColorEqualToColor(CGColor color, CGColor other)`: Memcmp equality
- `CGColorCompare(CGColor color, CGColor otherColor)`: Color comparison for sorting

**Alpha Transparency:**
- `CGAlphaIsTransparent(float a)`: Check if transparent (assumes 16-bit)
- `CGAlphaIsTransparentWithBitDepth(float a, unsigned int depth)`: With explicit bit depth
- `CGAlphaIsOpaque(float a)`: Check if opaque (16-bit)
- `CGAlphaIsOpaqueWithBitDepth(float a, unsigned int depth)`: With explicit bit depth
- `CGColorIsTransparent(CGColor color)`: Check color transparency
- `CGColorIsOpaque(CGColor color)`: Check color opacity

**Alpha Manipulation:**
- `CGColorBySettingAlpha(CGColor color, float alpha)`: Set alpha
- `CGColorSetAlpha(CGColor color, float alpha)`: Alias for BySettingAlpha
- `CGColorAddAlpha(CGColor color, float alpha)`: Add to alpha
- `CGColorSubtractAlpha(CGColor color, float alpha)`: Subtract from alpha
- `CGColorMultiplyAlpha(CGColor color, float alpha)`: Multiply alpha

**Color Manipulation:**
- `CGColorDim(CGColor color, float value)`: Darken using HSLA
- `CGColorLighten(CGColor color, float value)`: Lighten (negative dim)
- `CGColorByMultiplingSaturation(CGColor color, float factor)`: Scale saturation
- `CGColorDesaturate(CGColor color, float value)`: Reduce saturation
- `CGColorSaturate(CGColor color, float value)`: Increase saturation
- `CGColorInvertRGB(CGColor color)`: Invert RGB, keep alpha
- `CGColorInvertRGBA(CGColor color)`: Invert all components
- `CGColorSuggestTextColor(CGColor color)`: Black or white based on luminance
- `CGColorEnsureContrastWithColorAndMargin(CGColor color, CGColor otherColor, float margin)`: Ensure contrast
- `CGColorEnsureContrastWithColor(CGColor color, CGColor otherColor)`: Ensure contrast (0.25 margin)

#### Color Difference and Interpolation

**`struct CGColorDiff`**: Color difference with `float v[4]` (same size as CGColor).
- `CGColorDiffMake(v0, v1, v2, v3)`: Create diff
- `CGColorDiffMakeWithComponents(float value[4])`: From array
- `CGColorDiffAdd(a, b)`: Add diffs
- `CGColorDiffSubtract(a, b)`: Subtract diffs
- `CGColorDiffZero`: Zero constant

**Interpolation:**
- `CGColorAddDiff(CGColor a, CGColorDiff b)`: Apply diff to color
- `CGColorMakeWithInterpolatedHSBAComponents(float hsba_start[4], float hsba_end[4], double x)`: Interpolate HSBA
- `CGHSBAComponentsPrepareForInterpolation(float start[4], float end[4])`: Adjust HSBA for smooth interpolation
- `CGColorInterpolate(CGColor start, CGColor end, double x)`: Interpolate two colors
- `CGColorInterpolateAdditive(CGColor start, CGColor end, double x)`: Interpolate, return diff

#### Named Color Constants

**`CGColorConstants.h`**: 140+ named color functions using the pattern `CGColorMakeAliceBlue()`, `CGColorMakeAzure()`, etc. Also provides `CGColorData*` macros for static initialization. Includes standard CSS/X11 colors plus transparent, clear, and several artist pigment colors (Alizarin Crimson, Cadmium Yellow, Prussian Blue, etc.).

**`CGColorNames.h`**: Color name utilities.
- `CGColorMakeWithUTF8String(char *s)`: Parse named color string
- `CGColorMakeWithRandomName(void)`: Random named color
- `CGColorMakeWithNameAtIndex(unsigned int index)`: Color by name index
- `CGColorNameAtIndex(unsigned int index)`: Get name by index
- `CGColorGetCommonName(CGColor color)`: Find closest named color

### 3.3. `mulle-bitmap` - Bitmap and Image Handling

The bitmap subsystem manages pixel buffers and image I/O.

#### Core Bitmap Types

**`CGPixelPoint`**: Integer-based pixel position with `x` and `y` (`NSInteger`).
- `CGPixelPointMake(x, y)`: Create pixel coordinate

**`CGPixelSize`**: Integer-based pixel dimensions with `width` and `height`.
- `CGPixelSizeMake(w, h)`: Create pixel size

**`CGPixelRect`**: Integer-based pixel rectangle.
- `CGPixelRectMake(x, y, w, h)`: Create pixel rectangle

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
- `CGBitmapInfoMakeWHRGBABytes()`: Create info for standard RGBA bytes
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
- `CGBitmapIsNull()`: Check for null bitmap

#### Bitmap Operations

**Conversion and Copying:**
- `CGBitmapConvert()`: Convert between formats and/or resize
- `CGBitmapCopy()`: Duplicate bitmap
- `CGBitmapNeedsConversion()`: Check if conversion is needed

**Image I/O (via STB):**
- `CGBitmap+STBImage.h`: Loading images (PNG, JPEG, BMP, etc.) via `stb_image.h`
- `CGBitmap+BMP.h`: BMP format support
- `stb_image.h`, `stb_image_resize2.h`, `stb_image_write.h`: Embedded STB libraries

**Pixel Access:**
- `_CGBitmapGetPixelRGBAFloatComponents()`: Read pixel as RGBA float[4]
- `CGBitmapColorAverage1x1AtPoint()`: Sample color at fractional coordinates

### 3.4. `mulle-path` - Vector Path System

The path subsystem provides 2D vector graphics capabilities with winding number support. Designed for NanoVG compatibility and mulle-geometry integration.

#### Path Commands and Types

**`CGPathCommand`**: Enum stored as int in float arrays.
- `CGPathMoveCommand` (0): Start new subpath
- `CGPathLineCommand` (1): Line to point
- `CGPathBezierCommand` (2): Cubic Bezier curve
- `CGPathCloseSubpathCommand` (3): Close current subpath
- `CGPathFillStyleCommand` (4): Mark subpath as hole/solid
- `CGPathQuadCommand` (5): Quadratic Bezier curve
- `CGPathCircleSegmentCommand` (6): Arc/circle segment

**`CGPathFillStyle`**: Enum for path fill style.
- `CGPathFillStyleSolid = CARotationDirectionClockWise` (default)
- `CGPathFillStyleHole = CARotationDirectionCounterClockWise`

**`struct CGPath`**: Path stored as command sequences in a `mulle_floatarray`.
- Fields: `_floats` (mulle_floatarray), `_lastLength`, `_cacheFlags`, `_bbox`, `_length`
- `CGPathRef`, `CGMutablePathRef`: typedefs for `struct CGPath *`

**`CGPathCacheFlags`**: Bitfield enum for cached properties.
- `CGPathCacheNone`, `CGPathCacheBoundsValid`, `CGPathCacheLengthValid`, `CGPathCacheWindingValid`

**Path Lifecycle:**
- `struct CGPath *CGPathCreate(struct mulle_allocator *allocator)`: Create heap path
- `void _CGPathInit(struct CGPath *path, struct mulle_allocator *allocator)`: Init stack path
- `void _CGPathDone(struct CGPath *path)`: Deinit
- `void CGPathDestroy(struct CGPath *path)`: Free heap path
- `struct CGPath *CGPathCopy(struct CGPath *path, struct mulle_allocator *allocator)`: Deep copy
- `struct CGPath *CGPathCreateMutable(void)`: Create with NULL allocator

**Path Drawing Commands (main API):**
- `void CGPathMoveToPoint(CGPath *path, CGPoint point)`: Start new subpath
- `void CGPathAddLineToPoint(CGPath *path, CGPoint point)`: Line segment
- `void CGPathAddCurveToPoint(CGPath *path, CGPoint control1, CGPoint control2, CGPoint point)`: Cubic Bezier
- `void CGPathAddQuadToPoint(CGPath *path, CGPoint control1, CGPoint point)`: Quadratic Bezier
- `void CGPathAddCircleSegmentToPoint(CGPath *path, CGPoint center_point, CGPoint end_point)`: Arc segment
- `void CGPathCloseSubpath(CGPath *path)`: Close subpath (must call before SetSubpathFillStyle)
- `void CGPathSetSubpathFillStyle(CGPath *path, CGPathFillStyle value)`: Mark as hole (call after CloseSubpath)

**Arc Drawing:**
- `void CGPathAddArcToPoint(CGPath *path, CGPoint control1, CGPoint point, CGFloat radius)`: Arc through two points
- `void CGPathAddArcWithCenter(CGPath *path, CGPoint point, CGFloat radius, CAAngle a0, CARotation r0)`: **PREFERRED** - Arc with angle + rotation
- `void CGPathAddArcWithCenterAndAngles(CGPath *path, CGPoint point, CGFloat radius, CAAngle a0, CAAngle a1, CARotationDirection dir)`: Arc with two angles + direction
- `void CGPathAddArc(CGPath *path, CGAffineTransform *xform, float cx, float cy, float radius, float radians0, float radians1, CARotationDirection direction)`: NOT recommended - raw radians API

**Alternative (x,y) API (static inline wrappers):**
- `void CGPathMoveTo(CGPath *path, CGAffineTransform *xform, float x, float y)`
- `void CGPathAddLineTo(CGPath *path, CGAffineTransform *xform, float x, float y)`
- `void CGPathAddCurveTo(CGPath *path, CGAffineTransform *xform, float c1x, float c1y, float c2x, float c2y, float x, float y)`
- `void CGPathAddQuadTo(CGPath *path, CGAffineTransform *xform, float cx, float cy, float x, float y)`
- `void CGPathAddArcTo(CGPath *path, CGAffineTransform *xform, float cx, float cy, float x, float y, float r)`

**Path Queries:**
- `CGRect CGPathGetBounds(CGPath *path)`: Get cached/computed bounding box (NULL-safe)
- `CGFloat CGPathGetLength(CGPath *path)`: Get cached/computed path length (NULL-safe)
- `CAPose CGPathGetPoseAtFraction(CGPath *path, float fraction)`: Interpolate position + normal at fraction
- `CAPose _CGPathGetPoseAtFraction(CGPath *path, float fraction)`: No NULL-check variant
- `CGPoint CGPathGetPointAtFraction(CGPath *path, float fraction)`: Position at fraction
- `CARotation CGPathGetRotationAtFraction(CGPath *path, float fraction)`: Rotation at fraction
- `CARotation CGPathGetTopologyAwareNormalAtFraction(CGPath *path, float fraction, CGPoint position, CARotation geometricNormal)`: Fill-context-aware normal
- `struct CGPath *CGPathByApplyingTransform(CGPath *path, CGAffineTransform transform, struct mulle_allocator *allocator)`: Transform path

**Hit Testing:**
- `CGPoint CGPathNearestStrokePoint(CGPath *path, CGPoint point, CGFloat strokeWidth)`: Nearest point on stroked path
- `int CGPathContainsFillPoint(CGPath *path, CGPoint point)`: Point in fill test

**Winding Functions:**
- `float CGPathCalculateArea(CGPath *path)`: Signed area (CW=positive, CCW=negative)
- `float CGPathCalculateSubpathArea(CGPath *path, unsigned int subpathStartIndex)`: Subpath area
- `float _CGPathCalculateAreaForCommands(float *commands, unsigned int count)`: Area from raw commands
- `int CGPathIsClockwise(CGPath *path)`: Check CW winding
- `int CGPathIsCounterClockwise(CGPath *path)`: Check CCW winding
- `int CGPathGetWindingNumberAtPoint(CGPath *path, CGPoint point)`: Winding number via ray casting
- `int CGPathGetWindingNumberAtPointWithVirtualClosure(CGPath *path, CGPoint point)`: With implicit closure
- `void _CGPathFixWindingDirections(CGPath *path)`: Rewind hole subpaths to correct direction
- `void CGPathFixWindingDirectionsIfNeeded(CGPath *path)`: Check cache, fix if needed
- `unsigned int *CGPathFindSubpathIndices(CGPath *path, unsigned int *outCount)`: Get subpath start indices

**Low-Level Access:**
- `float *CGPathGetLastCommand(CGPath *path)`: Get last command pointer
- `int CGPathGetLastCommandType(CGPath *path)`: Get last command type

**Internal Functions (for rewinding):**
- `void _CGPathRewindLastSubpath(struct CGPath *path)`: Rewind the last subpath
- `void _CGPathReverseLineSegment(CGPoint *start, CGPoint *end)`: Reverse line
- `void _CGPathReverseQuadSegment(CGPoint *start, CGPoint *control, CGPoint *end)`: Reverse quad
- `void _CGPathReverseBezierSegment(CGPoint *start, CGPoint *cp1, CGPoint *cp2, CGPoint *end)`: Reverse cubic
- `void _CGPathComputeFineBounds(CGPath *path)`, `void _CGPathComputeCoarseBounds(CGPath *path)`: Bounds computation
- `CGFloat _CGPathComputeLength(CGPath *path)`: Length computation

#### Point Distance Functions (`CGPoint+Distance.h`)

Distance from a point to various geometric primitives. All return `CGFloat` distance and output closest point via `*closest_point`.

- `CGFloat CGPointDistanceToLine(CGPoint point, CGPoint start, CGPoint end, CGPoint *closest_point)`: Distance to line segment
- `CGFloat CGPointDistanceToBezier(CGPoint point, CGPoint p0, CGPoint p1, CGPoint p2, CGPoint p3, CGPoint *closest_point)`: Distance to cubic Bezier
- `CGFloat CGPointDistanceToQuad(CGPoint point, CGPoint p0, CGPoint p1, CGPoint p2, CGPoint *closest_point)`: Distance to quadratic Bezier
- `CGFloat CGPointDistanceToArc(CGPoint point, CGPoint center, CGFloat radius, CGFloat startAngle, CGFloat endAngle, CARotationDirection direction, CGPoint *closest_point)`: Distance to arc

#### Winding Number Functions (`CGPoint+WindingNumber.h`)

Winding number contribution from individual geometric primitives, used for ray-casting point-in-polygon tests.

- `int CGPointGetWindingNumberForLine(CGPoint point, CGPoint start, CGPoint end)`: Winding contribution from line segment
- `int CGPointGetWindingNumberForBezier(CGPoint point, CGPoint p0, CGPoint p1, CGPoint p2, CGPoint p3)`: Winding from cubic Bezier (20 samples)
- `int CGPointGetWindingNumberForQuad(CGPoint point, CGPoint p0, CGPoint p1, CGPoint p2)`: Winding from quadratic Bezier (15 samples)
- `int CGPointGetWindingNumberForArc(CGPoint point, CGPoint center, CGFloat radius, CGFloat startAngle, CGFloat endAngle, CARotationDirection direction)`: Winding from arc (20 samples)

### 3.5. `mulle-layout` - Rectangle Layout System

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

### 3.6. `mulle-quadtree` - Spatial Indexing

Efficient rectangle storage and querying.

#### `struct mulle_quadtree`

Opaque quadtree structure for spatial partitioning.

**Lifecycle**:
- `mulle_quadtree_create()`: Create quadtree
  - Parameters: `rect` (world bounds), `max_levels`, `max_points_per_node`, `allocator`
  - Returns: Pointer to quadtree or NULL
- `mulle_quadtree_destroy()`: Free quadtree memory
- `mulle_quadtree_reset()`: Clear and reuse with new bounds

**Insertion and Removal**:
- `mulle_quadtree_insert()`: Add rectangle with payload
- `mulle_quadtree_remove_payload()`: Remove by payload and rect
- `mulle_quadtree_change_payload()`: Update payload for existing entry

**Queries**:
- `mulle_quadtree_find_point()`: Find rectangles containing point (callback)
- `mulle_quadtree_find_intersecting_rect()`: Find intersecting rectangles (callback)
- `mulle_quadtree_walk()`: Visit all rectangles (callback)
- `mulle_quadtree_count()`: Get total rectangle count

**Callback Type**:
- `typedef void (*mulle_quadtree_callback)(CGRect rect, void* payload, void* context)`

**Debugging**:
- `mulle_quadtree_dump()`: Print tree structure to FILE*

### 3.7. `mulle-fparray` - Float/Point Array Utilities

Utility functions for managing arrays of floats and points. Uses `mulle_floatarray` for allocation-tracked storage.

### 3.8. `mulle-hexcolor` - Hex Color Parsing

Utilities for parsing hexadecimal color strings. Provides `CGHexColor` type and conversion functions used by mulle-color's named color system.

### 3.9. `mulle-frame` - Geometry-Bitmap Integration

Bridge between `mulle-geometry` and `mulle-bitmap`, providing operations combining CGRect with CGBitmap.

## 4. Performance Characteristics

**Geometric Operations**:
- Most CGRect, CGPoint, CGSize, CAAngle, CARotation operations are O(1) inline functions
- No dynamic allocation for basic geometry types
- Struct copying is efficient on modern compilers

**Color Operations**:
- All RGBA operations are O(1) inline functions
- HSLA/HSVA/HSBA/OKLab conversions are non-inline but O(1)
- Color interpolation is O(1)
- Named color lookups are inline through hex conversion

**Bitmap Operations**:
- Pixel access: O(1) via stride calculations
- Conversion/resizing: O(width × height) using STB algorithms
- Line access: O(1) pointer arithmetic

**Path Operations**:
- Command storage: Flat float arrays for cache locality
- Bounding box: Cached after computation (with winding validity)
- Length calculation: Cached
- Winding calculation: O(n) per subpath
- Distance functions: O(1) for lines, O(samples) for curves
- Not thread-safe (mutable by design)

**Quadtree Performance**:
- Insertion: O(log n) average, O(max_levels) worst case
- Point query: O(log n + k) where k is result count
- Space complexity: O(n)
- Not thread-safe

**Layout Operations**:
- All operations are O(1)
- No dynamic allocation
- Stack-allocable state structure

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

**Naming Conventions**:
- Functions with `_` prefix don't check for NULL parameters (faster but unsafe)
- Functions without `_` prefix are NULL-safe
- Use `_` variants inside performance-critical loops when pointers are validated
- Use non-`_` variants at API boundaries

**Coordinate Systems**:
- Y increases downward in screen coordinates
- Positive rotations are clockwise (opposite of math convention)
- Use `CGRectStandardize()` before operations assuming positive dimensions
- Integer pixel coordinates for bitmap operations, float coordinates for geometry

**Angle vs Rotation**:
- `CAAngle`: Absolute orientation [0, 2π), origin at east (3 o'clock). Use for static directions.
- `CARotation`: Relative turn amount or absolute orientation, fraction of full circle, origin at north (12 o'clock). Use for animation and rotation amounts.
- Prefer `CARotation` over `CAAngle` for animation and path operations.
- `CARotationNormalize()` destroys multi-turn information; use CARotationAdd/Subtract for composition.

**Color Usage**:
- All color components are [0,1] float range
- CGColor is value type (struct), copied by value, no allocation needed
- Use named color functions (`CGColorMakeRed()`, etc.) for readability
- Use HSBA for color adjustments (dim, saturate), RGBA for rendering
- HSBA ↔ RGBA conversion is lossy; keep separate HSBA for manipulation
- Use `CGColorDiff` + `CGColorInterpolateAdditive` for animation color blending

**Path Usage**:
- Every subpath MUST start with `CGPathMoveToPoint`
- Call `CGPathCloseSubpath` before `CGPathSetSubpathFillStyle` for holes
- Prefer `CGPathAddArcWithCenter` over `CGPathAddArcWithCenterAndAngles` for arcs
- `CGPathAddArc` is NOT recommended (raw radians, error-prone)
- Call `CGPathFixWindingDirectionsIfNeeded` before fill operations
- Bounds and length are cached; invalidate cache manually only if needed

**Quadtree Usage**:
- Choose conservative `max_levels` (3-5) to avoid performance degradation
- Larger `max_points_per_node` (100-200) works well for typical use cases
- Use `mulle_quadtree_reset()` instead of destroy/create for reuse

### Common Pitfalls

**Angle/Rotation Confusion**:
- `CAAngle` has origin at EAST (0 = 3 o'clock), `CARotation` has origin at NORTH (0 = 12 o'clock)
- `CARotation` 0.25 = 90° clockwise (CAAngle rotates clockwise from north to east)
- Never assume radians semantics for `CARotation` values; use conversion functions
- `M_PI_2f` offset applies when converting between the two systems

**Color Mistakes**:
- Don't use CGColor as a pointer (it's a value type, 16 bytes)
- HSBA ↔ RGBA is lossy; don't round-trip for storage
- `CGSaturationIsDesaturated()` uses the same threshold as alpha transparency

**Path Mistakes**:
- Don't add geometry after `CGPathCloseSubpath` without a new `CGPathMoveToPoint`
- Fill style must follow CloseSubpath, not precede it
- `CGPathContainsFillPoint` requires `CGPathFixWindingDirectionsIfNeeded` first
- Hole subpaths need explicit `CGPathSetSubpathFillStyle(path, CGPathFillStyleHole)`
- All subpaths default to solid; only call SetSubpathFillStyle for holes

**Geometry Errors**:
- `CGRectGetMaxX()` and `CGRectGetMaxY()` return first point **outside** rectangle
- `CGRectIntersectsRect()` returns false for adjacent rectangles
- Never pass NaN values to `Make()` functions (will assert)

**Bitmap Mistakes**:
- Don't assume stride equals `width * pixel_size` (may have padding)
- Don't mix encodings without conversion
- Don't forget to free bitmap memory (check `allocator` field)

### Idiomatic Usage

**Path Creation with Holes**:
```c
CGPathMoveToPoint( path, CGPointMake( 0, 0));       // Outer rect
CGPathAddLineToPoint( path, CGPointMake( 100, 0));
CGPathAddLineToPoint( path, CGPointMake( 100, 100));
CGPathAddLineToPoint( path, CGPointMake( 0, 100));
CGPathCloseSubpath( path);                           // Close, then mark as hole

CGPathMoveToPoint( path, CGPointMake( 25, 25));     // Inner hole (rect)
CGPathAddLineToPoint( path, CGPointMake( 75, 25));
CGPathAddLineToPoint( path, CGPointMake( 75, 75));
CGPathAddLineToPoint( path, CGPointMake( 25, 75));
CGPathCloseSubpath( path);
CGPathSetSubpathFillStyle( path, CGPathFillStyleHole);

CGPathFixWindingDirectionsIfNeeded( path);           // Fix winding before fill test
```

**Color Interpolation for Animation**:
```c
CGColorDiff   diff;

diff = CGColorInterpolateAdditive( startColor, endColor, t);
currentColor = CGColorAddDiff( currentColor, diff);
```

## 6. Integration Examples

### Example 1: Path Creation with Holes

```c
#include <mulle-gfx/mulle-gfx.h>

void   create_shape_with_hole( void)
{
   struct mulle_allocator   *allocator;
   struct CGPath            *path;

   allocator = mulle_allocator_get_stdlib();
   path      = CGPathCreate( allocator);

   CGPathMoveToPoint( path, CGPointMake( 0, 0));
   CGPathAddLineToPoint( path, CGPointMake( 100, 0));
   CGPathAddLineToPoint( path, CGPointMake( 100, 100));
   CGPathAddLineToPoint( path, CGPointMake( 0, 100));
   CGPathCloseSubpath( path);  // solid outer

   CGPathMoveToPoint( path, CGPointMake( 25, 25));
   CGPathAddLineToPoint( path, CGPointMake( 75, 25));
   CGPathAddLineToPoint( path, CGPointMake( 75, 75));
   CGPathAddLineToPoint( path, CGPointMake( 25, 75));
   CGPathCloseSubpath( path);
   CGPathSetSubpathFillStyle( path, CGPathFillStyleHole);

   CGPathFixWindingDirectionsIfNeeded( path);

   if( CGPathContainsFillPoint( path, CGPointMake( 50, 50)))
      printf( "Error: point in hole should be empty\n");
   if( CGPathContainsFillPoint( path, CGPointMake( 10, 10)))
      printf( "Point in outer area is filled\n");

   CGPathDestroy( path);
}
```

### Example 2: Color Manipulation

```c
#include <mulle-gfx/mulle-gfx.h>

void   color_operations( void)
{
   CGColor     base;
   CGColor     dimmed;
   CGColor     desaturated;
   float       hsva[ 4];

   base = CGColorMakeRed();

   dimmed      = CGColorDim( base, 0.3f);
   desaturated = CGColorDesaturate( base, 0.5f);

   CGColorGetHSVAComponents( base, hsva);
   printf( "Red HSV: h=%.2f s=%.2f v=%.2f a=%.2f\n",
           hsva[ 0], hsva[ 1], hsva[ 2], hsva[ 3]);
   printf( "Red gray level: %.3f\n", CGColorGetGray( base));
   printf( "Text color on red: %s\n",
           CGColorEqualToColor( CGColorSuggestTextColor( base),
                                CGColorMakeWhite()) ? "white" : "black");
}
```

### Example 3: Path Interpolation

```c
#include <mulle-gfx/mulle-gfx.h>

void   path_interpolation_example( void)
{
   struct mulle_allocator   *allocator;
   struct CGPath            *path;
   float                    fraction;
   CGPoint                  point;
   CARotation               rotation;

   allocator = mulle_allocator_get_stdlib();
   path      = CGPathCreate( allocator);

   CGPathMoveToPoint( path, CGPointMake( 0, 0));
   CGPathAddCurveToPoint( path,
                          CGPointMake( 50, 0),
                          CGPointMake( 50, 100),
                          CGPointMake( 100, 100));

   for( fraction = 0.0f; fraction <= 1.0f; fraction += 0.1f)
   {
      point    = CGPathGetPointAtFraction( path, fraction);
      rotation = CGPathGetRotationAtFraction( path, fraction);
      printf( "t=%.1f: pos=(%.1f,%.1f) rot=%.3f\n",
              fraction, point.x, point.y, (double) rotation);
   }

   CGPathDestroy( path);
}
```

### Example 4: Basic Geometry Operations

```c
#include <mulle-gfx/mulle-gfx.h>

void   calculate_layout_bounds( void)
{
   CGRect     container;
   CGRect     item1;
   CGRect     item2;
   CGRect     union_rect;
   CGFloat    distance;

   container = CGRectMake( 0, 0, 800, 600);
   item1     = CGRectMake( 50, 50, 200, 150);
   item2     = CGRectMake( 300, 50, 200, 150);

   if( CGRectContainsRect( container, item1))
      printf( "Item 1 fits in container\n");

   union_rect = CGRectUnion( item1, item2);

   distance = CGPointDistanceToPoint( CGRectGetCenterPoint( item1),
                                      CGRectGetCenterPoint( item2));
   printf( "Distance between centers: %.2f\n", (double) distance);
}
```

### Example 5: Bitmap Creation and Conversion

```c
#include <mulle-gfx/mulle-gfx.h>

struct CGBitmap   convert_to_rgba( struct CGBitmap src)
{
   struct mulle_allocator   *allocator;
   struct CGBitmapInfo      dst_info;
   struct CGBitmap          dst;

   allocator = mulle_allocator_get_stdlib();
   dst_info  = CGBitmapInfoMakeWHRGBABytes( CGBitmapGetWidth( src),
                                            CGBitmapGetHeight( src));

   if( ! CGBitmapNeedsConversion( src, dst_info))
      return( CGBitmapCopy( src, allocator));

   dst = CGBitmapConvert( src, dst_info, allocator);
   if( CGBitmapIsNull( dst))
      fprintf( stderr, "Bitmap conversion failed\n");

   return( dst);
}
```

### Example 6: Quadtree Spatial Queries

```c
#include <mulle-gfx/mulle-gfx.h>

struct collision_context { int count; };

void   collision_callback( CGRect rect, void *payload, void *context)
{
   struct collision_context   *ctx;

   ctx = (struct collision_context *) context;
   ctx->count++;
   printf( "Found collision with object %p at (%.1f, %.1f)\n",
           payload, (double) rect.origin.x, (double) rect.origin.y);
}

void   spatial_query_example( void)
{
   struct mulle_allocator       *allocator;
   struct mulle_quadtree        *tree;
   CGRect                       world;
   CGRect                       objects[ 3];
   CGPoint                      query_point;
   struct collision_context     ctx;
   int                          i;

   allocator = mulle_allocator_get_stdlib();
   world     = CGRectMake( 0, 0, 1000, 1000);
   tree      = mulle_quadtree_create( world, 3, 100, allocator);

   objects[ 0] = CGRectMake( 100, 100, 50, 50);
   objects[ 1] = CGRectMake( 150, 150, 50, 50);
   objects[ 2] = CGRectMake( 500, 500, 100, 100);

   for( i = 0; i < 3; i++)
      mulle_quadtree_insert( tree, objects[ i], &objects[ i]);

   query_point = CGPointMake( 120, 120);
   ctx.count   = 0;
   mulle_quadtree_find_point( tree, query_point, collision_callback, &ctx);
   printf( "Found %d objects at (%.1f, %.1f)\n", ctx.count,
           (double) query_point.x, (double) query_point.y);

   mulle_quadtree_destroy( tree);
}
```

### Example 7: Rectangle Layout System

```c
#include <mulle-gfx/mulle-gfx.h>

void   layout_button_row( void)
{
   struct MulleLayout   layout;
   CGRect               container;
   MulleEdgeInsets      container_insets;
   MulleEdgeInsets      button_margins;
   CGSize               button_size;
   CGRect               button_rect;
   int                  i;

   container        = CGRectMake( 0, 0, 400, 300);
   container_insets = MulleEdgeInsetsMake( 10, 10, 10, 10);
   MulleLayoutInit( &layout, container, container_insets);

   button_size    = CGSizeMake( 80, 30);
   button_margins = MulleEdgeInsetsMake( 5, 5, 5, 5);

   for( i = 0; i < 10; i++)
   {
      button_rect = MulleLayoutAddToRow( &layout, button_size, button_margins);
      if( CGRectIsNull( button_rect))
      {
         MulleLayoutNewRow( &layout);
         button_rect = MulleLayoutAddToRow( &layout, button_size,
                                            button_margins);
      }
      if( ! CGRectIsNull( button_rect))
      {
         printf( "Button %d: (%.1f, %.1f, %.1f, %.1f)\n", i,
                 (double) button_rect.origin.x,
                 (double) button_rect.origin.y,
                 (double) button_rect.size.width,
                 (double) button_rect.size.height);
      }
   }
   MulleLayoutDone( &layout);
}
```

## 7. Dependencies

**Direct mulle-sde Dependencies:**
- `mulle-core`: Foundational C library providing allocators, buffers, threads, and core utilities
- `zlib` (included via amalgamated dependency): Compression support
- `math` (OS library, `m`): Standard math library for floating-point operations
- `z` (OS library): zlib compression

**Constituent Libraries** (amalgamated, not external dependencies):
- `mulle-bitmap`: Bitmap and pixel buffer management
- `mulle-color`: Color creation, manipulation, interpolation
- `mulle-frame`: Geometry-bitmap integration
- `mulle-geometry`: Core 2D geometric primitives
- `mulle-layout`: Rectangle layout system
- `mulle-path`: Vector path system with winding and interpolation
- `mulle-quadtree`: Spatial indexing
- `mulle-fparray`: Float/point array utilities
- `mulle-hexcolor`: Hex color parsing (used by mulle-color)

**Third-Party Code** (embedded):
- `stb_image.h`: Image loading (public domain)
- `stb_image_resize2.h`: Image resizing (public domain)
- `stb_image_write.h`: Image writing (public domain)

**Position in Dependency Hierarchy:**
- Depends on: `mulle-core` (foundational layer)
- Depended on by: Higher-level graphics and UI frameworks
- Peer libraries: None currently separate (all amalgamated)
