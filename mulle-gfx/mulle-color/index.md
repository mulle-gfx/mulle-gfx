# mulle-color Library Documentation for AI
<!-- Keywords: color, RGBA, HSL, HSV, HSB, interpolation -->

## 1. Introduction & Purpose

**mulle-color** is a C library providing color conversion and manipulation for graphics applications. It defines `struct CGColor` (compatible with `struct NVGcolor` from nanovg) as an RGBA representation where each component (red, green, blue, alpha) is a `float` in the range 0.0 to 1.0. The library converts between color models (RGB, HSL, HSV, HSB, OKLab), parses hex color strings and named colors, and performs operations like dimming, lightening, saturation adjustments, contrast ensuring, and interpolation.

Key features:
- Multiple color models: RGB, HSL, HSV, HSB, and experimental OKLab
- Compact hex format (`CGHexColor`) for storage and coding convenience
- 147+ named color constants matching HTML/CSS standards
- Color manipulation (dim, lighten, saturate, desaturate, invert, alpha ops)
- HSBA-based interpolation for smooth animation transitions
- Contrast-aware text color suggestion

This library depends on **mulle-hexcolor** (provides `CGHexColor` type, hex color names, and constants) and **mulle-c11** (C11 compatibility layer).

## 2. Key Concepts & Design Philosophy

### Core Concepts

1. **RGBA as Primary Representation**: All colors are stored internally as RGBA with float components [0.0, 1.0]. Conversions from other models always produce RGBA.

2. **NVGcolor Compatibility**: `struct CGColor` is `typedef`'d from `struct NVGcolor` (configurable via `CG_COLOR_STRUCT_NAME`). This allows direct use with nanovg-based rendering without casts.

3. **Value-Type Design**: Colors are value types passed by value — no lifecycle functions needed. They are simple 16-byte structs (`float rgba[4]`).

4. **Inline-First Approach**: Most functions are `static inline` in headers. The library relies on compiler optimization (gcc -O2/-O3 or clang) to reduce them to near-nothing.

5. **Symbol Visibility**: Non-inline functions are marked with `MULLE__COLOR_GLOBAL` (defined in `generic/include.h`), which resolves to `MULLE_C_GLOBAL` (visibility attribute) when building the library, and `extern` when consuming it.

6. **Lossy Conversions by Design**: HSL/HSV↔RGB round-trips are intentionally lossy. Keep colors in the appropriate model for manipulation, then convert to RGBA for rendering.

### Design Philosophy

- **Trust the Optimizer**: Inline math compiles down to minimal instructions.
- **Direct Field Access**: Access `.r`, `.g`, `.b`, `.a` directly — idiomatic and encouraged.
- **Ranges Asserted in Debug**: Creation functions assert component ranges [0.0, 1.0] in debug builds.

## 3. Core API & Data Structures

### 3.1. `mulle-color.h` — Top-Level Include and Version

This is the main public header. Include `<mulle-color/mulle-color.h>` to get all functionality.

```c
#define MULLE__COLOR_VERSION  ((0UL << 20) | (0 << 8) | 2)

static inline unsigned int   mulle_color_get_version_major( void);
static inline unsigned int   mulle_color_get_version_minor( void);
static inline unsigned int   mulle_color_get_version_patch( void);

MULLE__COLOR_GLOBAL
uint32_t   mulle_color_get_version( void);
```

This header also includes all sub-headers: `CGColor.h`, `CGColorConstants.h`, `CGColorDiff.h`, `CGColorNames.h`.

### 3.2. `generic/include.h` — Symbol Visibility and Dependency Includes

This internal header is `#include`'d by all public headers via `"include.h"`. It:

- Includes `<mulle-c11/mulle-c11.h>` and `<mulle-hexcolor/mulle-hexcolor.h>`
- Defines `MULLE__COLOR_GLOBAL` as `MULLE_C_GLOBAL` (when building) or `extern` (when consuming)

### 3.3. `CGColor.h` — Core Color Type and Operations

#### `struct CGColor` (identical layout to `struct NVGcolor`)

```c
struct CG_COLOR_STRUCT_NAME   // default: NVGcolor
{
   union
   {
      float   rgba[ 4];
      struct
      {
         float  r, g, b, a;
      };
   };
};

typedef struct CG_COLOR_STRUCT_NAME   CGColor;
```

- **Purpose**: The fundamental RGBA color type.
- **Key Fields**: `.r`, `.g`, `.b`, `.a` — direct component access (each 0.0–1.0). `.rgba[4]` — array access.
- **Lifecycle**: No lifecycle functions (value type). Declare and assign.
- **Size**: 16 bytes (4 floats).

#### Color Creation — Basic RGBA

```c
static inline CGColor   CGColorMake( float r, float g, float b, float a);
static inline CGColor   CGColorMakeWithRGBA( float r, float g, float b, float a);
static inline CGColor   CGColorMakeWithRGB( float r, float g, float b);
static inline CGColor   CGColorMakeWithRGBAComponents( float rgba[ 4]);
static inline CGColor   CGColorMakeWithRGBComponents( float rgb[ 3]);
```

`CGColorMake` and `CGColorMakeWithRGBA` are identical. All assert components in [0.0, 1.0].

#### Color Creation — Byte-Based (0–255 range)

```c
static inline CGColor   CGColorMakeWithRGBABytes( unsigned char r, unsigned char g, unsigned char b, unsigned char a);
static inline CGColor   CGColorMakeWithRGBBytes( unsigned char r, unsigned char g, unsigned char b);
static inline CGColor   CGColorMakeWithRGBAByteComponents( unsigned char rgba[ 4]);
static inline CGColor   CGColorMakeWithRGBByteComponents( unsigned char rgb[ 3]);
```

Divide each byte by 255.0 to produce float components.

#### Color Creation — Grayscale

```c
static inline CGColor   CGColorMakeWithGray( float gray);
static inline CGColor   CGColorMakeWithGrayByte( unsigned char gray);
static inline CGColor   CGColorMakeWithGrayAlpha( float gray, float alpha);
static inline CGColor   CGColorMakeWithGrayAlphaBytes( unsigned char gray, unsigned char alpha);
```

All components set to the gray value. `CGColorMakeWithGray` produces opaque (alpha=1.0).

#### Color Creation — Hex Color

```c
static inline CGColor   CGColorMakeWithHexColor( CGHexColor color);
```

Converts a `CGHexColor` (R G B A bytes packed into `uintptr_t`, R at bits 24–31) to RGBA float components.

```c
static inline CGHexColor   CGHexColorMakeWithColor( CGColor color);
```

Reverse: converts RGBA float components to `CGHexColor`. (Multiplies each component by 0xFF, packs into integer.)

#### Color Creation — HSL

```c
MULLE__COLOR_GLOBAL
CGColor  CGColorMakeWithHSLA( float h, float s, float l, float a);

static inline CGColor   CGColorMakeWithHSL( float h, float s, float l);
static inline CGColor   CGColorMakeWithHSLAComponents( float hsla[ 4]);
static inline CGColor   CGColorMakeWithHSLComponents( float hsl[ 3]);
```

H, S, L, A all in [0.0, 1.0]. Hue 0.0 and 1.0 represent the same color. Implementation adapted from nanovg. Non-inline.

#### Color Creation — HSV

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithHSVA( float h, float s, float v, float a);

static inline CGColor   CGColorMakeWithHSV( float h, float s, float v);
static inline CGColor   CGColorMakeWithHSVAComponents( float hsva[ 4]);
static inline CGColor   CGColorMakeWithHSVComponents( float hsv[ 3]);
```

Similar to HSL but uses the HSV model. H, S, A are asserted in [0.0, 1.0] in debug builds. R, G, B outputs are clamped to [0.0, 1.0]. Non-inline.

#### Color Creation — HSB

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithHSBA( float h, float s, float b, float a);

static inline CGColor   CGColorMakeWithHSB( float h, float s, float b);
static inline CGColor   CGColorMakeWithHSBAComponents( float hsba[ 4]);
static inline CGColor   CGColorMakeWithHSBComponents( float hsb[ 3]);
```

HSB differs from HSV: h is clamped via `fmodf` with absolute value (wraps negative hues), s and b are clamped to [0, 1]. Non-inline.

#### Color Creation — OKLab (Perceptually Uniform)

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithOKLabComponents( float Lab[ 4]);

static inline CGColor   CGColorMakeWithOKLab( float L, float a, float b, float alpha);
```

Converts from OKLab color space. Linearizes sRGB internally (the matrices are
defined on linear sRGB). Values outside [0, 1] in the intermediate linear step
are clamped. Round-trips are not exact for out-of-gamut inputs. The components
are: `Lab[0]` = L (perceptual lightness, 0–1), `Lab[1]` = a (green–red axis,
approx ±0.5), `Lab[2]` = b (blue–yellow axis, approx ±0.5), `Lab[3]` = alpha.

#### Color Creation — Random

```c
static inline CGColor   CGColorMakeRandom( CGHexColor color, CGHexColor mask);
static inline CGColor   CGColorMakeRandomOpaque( void);
static inline CGColor   CGColorMakeRandomHueOpaque( void);
static inline CGColor   CGColorMakeRandomHueOpaqueMinMax( float min, float max);
```

Uses `rand()`. `CGColorMakeRandom` clears the masked bits of the given color, then fills them with random bits. `CGColorMakeRandomOpaque` returns a random RGB with alpha=1.0. `CGColorMakeRandomHueOpaque` returns a fully saturated random hue.

#### Color Query/Extraction Functions

```c
static inline int    CGColorGetNumberOfComponents( CGColor color);   // always 4
static inline void   CGColorGetRGBAComponents( CGColor color, float rgba[ 4]);
static inline float   CGColorGetAlpha( CGColor color);               // returns color.a
static inline float   CGColorGetGray( CGColor color);                // Fast luma: Rec. 709 on gamma values, scaled by alpha
static inline float   CGColorGetLuminance( CGColor color);           // Proper relative luminance: linearizes first, then Rec. 709 (WCAG)
static inline float   CGColorGetContrastRatio( CGColor a, CGColor b); // WCAG 2.x contrast ratio (1.0–21.0)
static inline CGHexColor   CGColorGetHexColor( CGColor color);       // RGBA → packed hex

MULLE__COLOR_GLOBAL
void  CGColorGetHSLAComponents( CGColor color, float hsla[ 4]);

MULLE__COLOR_GLOBAL
void  CGColorGetHSVAComponents( CGColor color, float hsva[ 4]);

static inline void   CGColorGetHSBAComponents( CGColor color, float hsba[ 4]);  // same as GetHSVAComponents

MULLE__COLOR_GLOBAL
void  CGColorGetOKLabComponents( CGColor color, float Lab[ 4]);  // linearizes sRGB internally, output L/a/b/alpha
```

#### sRGB Transfer Functions

Convert between gamma-encoded sRGB (as stored in `CGColor`) and linear light.
Use when you need physically meaningful math (luminance, OKLab, perceptually
uniform interpolation).

```c
static inline float   CGColorComponentGetLinear( float c);           // sRGB EOTF (gamma → linear)
static inline float   CGColorComponentMakeWithLinear( float c);      // inverse EOTF (linear → gamma)
static inline void    CGColorGetLinearRGBAComponents( CGColor color, float linear[ 4]);  // alpha unchanged
static inline CGColor CGColorMakeWithLinearRGBAComponents( float linear[ 4]);
```

#### Alpha and Transparency Tests

```c
static inline int   CGAlphaIsTransparent( float a);
static inline int   CGAlphaIsTransparentWithBitDepth( float a, unsigned int depth);
static inline int   CGAlphaIsOpaque( float a);
static inline int   CGAlphaIsOpaqueWithBitDepth( float a, unsigned int depth);
static inline int   CGColorIsTransparent( CGColor color);
static inline int   CGColorIsOpaque( CGColor color);
```

Threshold-based: at default 16-bit depth, alpha < 0.5/65536 is transparent; alpha >= 1.0 - 0.5/65536 is opaque. Not exact 0.0/1.0 comparisons.

```c
static inline int   CGSaturationIsDesaturated( float a);
```

Returns true if the saturation value is below the 16-bit transparency threshold.

#### Color Comparison

```c
static inline int   CGColorEqualToColor( CGColor color, CGColor other);
```

Exact bitwise equality via `memcmp` over `sizeof(CGColor)`.

```c
int   CGColorCompare( CGColor color, CGColor otherColor);
```

Sorting comparison in YUV color space for visually pleasing ordering. Compares luminance first, then U, then V. Falls back to `memcmp`. Non-inline.

#### Color Manipulation — Brightness

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorDim( CGColor color, float value);

static inline CGColor   CGColorLighten( CGColor color, float value);
```

Both work via HSL: extract HSLA, adjust lightness, convert back. Lossy. `CGColorLighten` calls `CGColorDim` with `-value`. Non-inline.

#### Color Manipulation — Saturation

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorByMultiplingSaturation( CGColor color, float factor);

static inline CGColor   CGColorDesaturate( CGColor color, float value);  // factor = 1.0 - value
static inline CGColor   CGColorSaturate( CGColor color, float value);    // factor = 1.0 + value
```

All work via HSL extraction, saturation adjustment, and re-conversion. Lossy. Non-inline.

#### Color Manipulation — Alpha

```c
static inline CGColor   CGColorBySettingAlpha( CGColor color, float alpha);
static inline CGColor   CGColorSetAlpha( CGColor color, float alpha);     // same as BySettingAlpha
static inline CGColor   CGColorAddAlpha( CGColor color, float alpha);
static inline CGColor   CGColorSubtractAlpha( CGColor color, float alpha);
static inline CGColor   CGColorMultiplyAlpha( CGColor color, float alpha);
```

All modify `.a` directly and return the color. No clamping.

#### Color Manipulation — Inversion

```c
static inline CGColor   CGColorInvertRGB( CGColor color);   // invert RGB, keep alpha
static inline CGColor   CGColorInvertRGBA( CGColor color);  // invert all including alpha
```

#### Contrast and Text Color

```c
static inline CGColor   CGColorSuggestTextColor( CGColor color);
```

Returns black (0,0,0,1) if `CGColorGetLuminance(color) > 0.179`, white (1,1,1,1) otherwise. The threshold 0.179 is derived from the WCAG contrast ratio formula — it is the luminance at which black and white text have equal contrast.

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorEnsureContrastWithColorAndMargin( CGColor color,
                                                   CGColor otherColor,
                                                   float margin);

static inline CGColor   CGColorEnsureContrastWithColor( CGColor color, CGColor otherColor);
```

Returns color unchanged if the grayscale difference between the two colors is **at least** `margin`. If the difference is less than margin, adjusts color (dims or lightens) to achieve the required separation. Default margin is 0.25. Non-inline.

### 3.4. `CGColorConstants.h` — Predefined Color Constants

This header provides macros for static initialization and inline functions for 147+ named colors. All values come from `mulle-hexcolor` hex constants.

#### Macros (for static initializers)

```c
#define CGColorDataWithHexColor( hex)          // Initialize CGColor from CGHexColor at compile time
#define CGColorDataWithRGBA( red, green, blue, alpha)
#define CGColorDataWithRGBAComponents( rgba)
#define CGColorData<ColorName>                 // e.g., CGColorDataRed, CGColorDataGoldenrod
```

#### Inline Functions

```c
static inline CGColor   CGColorMake<ColorName>( void);   // e.g., CGColorMakeRed(), CGColorMakeGoldenrod()
```

Covers all standard CSS/HTML colors: Red, Green, Blue, Yellow, Cyan, Magenta, Black, White, Gray, Silver, Maroon, Olive, Navy, Purple, Teal, Lime, Fuchsia, Goldenrod, Crimson, Indigo, DarkSlateGray, LightSkyBlue, PaleVioletRed, RebeccaPurple, and 120+ more.

#### Special Colors

```c
#define CGColorDataTransparent    CGColorDataWithHexColor( 0x00000000)
#define CGColorDataClear          CGColorDataWithHexColor( 0x00000000)
#define CGColorDataPersianBlue    CGColorDataWithHexColor( 0x005ca9ff)

static inline CGColor   CGColorMakeTransparent( void);
static inline CGColor   CGColorMakeClear( void);
static inline CGColor   CGColorMakePersianBlue( void);
```

#### Bob Ross Color Palette

Additional painting-oriented colors: AlizarinCrimson, BrightRed, CadmiumYellow, DarkSienna, IndianYellow, MidnightBlack, PhthaloBlue, PhthaloGreen, PrussianBlue, SapGreen, TitaniumWhite, VanDykeBrown, YellowOchre, and Papaya.

### 3.5. `CGColorNames.h` — Named Color Parsing

#### Functions

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);
```

Parses a color from a UTF-8 string. Supports:
- Hex strings: `#fff`, `#ffffff`, `#ffffffff`, `#fff0`, `#ffffff00`
- CSS functional notation: `rgb(r,g,b)`, `rgba(r,g,b,a)`, `hsl(h,s,l)`, `hsla(h,s,l,a)` with support for `%`, `deg`, `turn`, `grad`, `rad` units on hue
- Named colors via `CGHexColorMakeWithCommonName` from mulle-hexcolor (linear search, ~147 names)

Returns `CGColorMakeWithHexColor(CGHexColorNotFound)` on failure. Non-inline.

```c
MULLE__COLOR_GLOBAL
char   *CGColorGetCommonName( CGColor color);
```

Returns the common name string for a color (delegates to `CGHexColorGetCommonName`). Returns `NULL` if no match. Non-inline.

```c
static inline CGColor   CGColorMakeWithRandomName( void);
static inline CGColor   CGColorMakeWithNameAtIndex( unsigned int index);
static inline char  *CGColorNameAtIndex( unsigned int index);
```

All delegate to corresponding `CGHexColor` functions from mulle-hexcolor.

### 3.6. `CGColorDiff.h` — Color Differences and Interpolation

#### `struct CGColorDiff`

```c
typedef struct CGColorDiff {
   float    v[ 4];
} CGColorDiff;

#define CGColorDiffZero   ((CGColorDiff) { 0 })
```

- **Purpose**: Represents a color delta, same size as CGColor (16 bytes) but semantically distinct. Used for additive interpolation. Dimensions are in HSBA space.

#### `union CGColorOrColorDiff`

```c
union CGColorOrColorDiff {
   CGColor       color;
   CGColorDiff   diff;
};
```

Allows storing either type in the same memory. Set to zero with `CGColorOrColorDiffZero`.

#### ColorDiff Operations

```c
static inline CGColorDiff   CGColorDiffMake( float v0, float v1, float v2, float v3);
static inline CGColorDiff   CGColorDiffMakeWithComponents( float value[ 4]);
static inline CGColorDiff   CGColorDiffAdd( CGColorDiff a, CGColorDiff b);
static inline CGColorDiff   CGColorDiffSubtract( CGColorDiff a, CGColorDiff b);
```

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorAddDiff( CGColor color, CGColorDiff diff);
```

Adds the diff to the color in HSBA space: extracts HSBA components, adds diff values, converts back via `CGColorMakeWithHSBAComponents`. Non-inline.

#### Interpolation

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithInterpolatedHSBAComponents( float hsba_start[ 4],
                                                      float hsba_end[ 4],
                                                      double x);
```

Interpolates between two HSBA arrays at position `x` (expected [0.0, 1.0]). Uses `CAInterpolate` (`start + x * (end - start)`). Caller is responsible for calling `CGHSBAComponentsPrepareForInterpolation` first. Non-inline.

```c
static inline void
   CGHSBAComponentsPrepareForInterpolation( float start[ 4], float end[ 4]);
```

Modifies `start` and `end` HSBA arrays in-place to achieve smooth interpolation:
1. **Hue wrapping**: If hue distance > 0.5, adjusts start hue by -1.0 or +1.0 for shorter path.
2. **Saturation shifting**: If one endpoint is more saturated, shifts the hue midpoint toward that endpoint.
3. **Alpha compensation**: If endpoints differ in alpha, reduces color component distances proportionally.

```c
MULLE__COLOR_GLOBAL
CGColor   CGColorInterpolate( CGColor start, CGColor end, double x);
```

High-level interpolation: extracts HSBA from both colors, calls `CGHSBAComponentsPrepareForInterpolation` (only if `0.0 < x < 1.0`), then interpolates. **Clamps x to [0.0, 1.0]** if outside range. Non-inline.

```c
MULLE__COLOR_GLOBAL
CGColorDiff   CGColorInterpolateAdditive( CGColor start, CGColor end, double x);
```

Same as `CGColorInterpolate` but returns a `CGColorDiff` (the delta between start and the interpolated result) rather than a full color. **Clamps x to [0.0, 1.0]** if outside range. Non-inline.

## 4. Performance Characteristics

### Time Complexity

- **Creation/Conversion**: O(1) for all operations. Most are simple arithmetic.
- **HSL/HSV Conversions**: O(1), trigonometric-free using conditional logic and `fmodf`.
- **OKLab Conversion**: O(1), uses `cbrtf` and matrix multiplications.
- **Color Comparison (Equal)**: O(1) — `memcmp` of 16 bytes.
- **Color Comparison (Sort)**: O(1) — YUV extraction and comparison.
- **Named Color Lookup**: O(n) linear search through ~147 names in mulle-hexcolor.

### Memory

- **`CGColor`**: 16 bytes (4 floats)
- **`CGColorDiff`**: 16 bytes (4 floats)
- **`CGHexColor`**: `sizeof(uintptr_t)` — 4 or 8 bytes platform-dependent

### Thread Safety

- **Stateless and pure**: All functions are side-effect-free.
- **No global mutable state**: Named color constants are read-only.
- **No locking required**: Safe for concurrent reads.
- **Not thread-safe for mutation** of the same value, but colors are typically passed by value.

### Performance Notes

- Inline functions compile to a handful of CPU instructions with optimization enabled.
- HSL/HSV round-trips involve multiple conditional branches — avoid repeated conversions.
- No heap allocations — everything is stack-based.

## 5. AI Usage Recommendations & Patterns

### Best Practices

1. **Use creation functions**: Always use `CGColorMake...` functions; they include assertions for valid ranges in debug builds.

2. **Prefer RGBA for storage**: Store final colors in RGBA. Convert to HSL/HSV/HSB only when performing model-specific operations (brightness, saturation).

3. **Use hex format for constants**: `CGColorMakeGoldenrod()` or `CGHexColorGoldenrod` for readability. Avoid magic float arrays.

4. **Interpolate in HSBA space**: For smooth animation transitions, use `CGHSBAComponentsPrepareForInterpolation` + `CGColorMakeWithInterpolatedHSBAComponents` (or the convenience `CGColorInterpolate`) rather than RGBA linear interpolation.

5. **Direct field access is idiomatic**: Access `.r`, `.g`, `.b`, `.a` directly.

6. **Use `CGColorMakeWithUTF8String` for user input**: It handles hex strings (`#fff`, `#ff8844`), CSS functional notation (`rgb(...)`, `hsl(...)`, `hsla(...)`), and named colors.

### Common Pitfalls

1. **Range violations**: Float components must be [0.0, 1.0]. Assertions exist in debug but may be stripped in release. Always validate untrusted input.

2. **Lossy round-trips**: Converting RGB→HSL→RGB does not produce the original value. Do not expect exact equality after round-trips.

3. **Hue wraparound**: 0.0 and 1.0 represent the same hue (red). Use `CGHSBAComponentsPrepareForInterpolation` to handle this when interpolating.

4. **Transparency thresholds**: `CGAlphaIsOpaque`/`CGAlphaIsTransparent` use bit-depth-based thresholds (default 16-bit), not exact float comparisons.

5. **No memory management**: CGColor is a value type. Do not attempt to free, retain, or release.

6. **Named color lookup is slow**: `CGColorMakeWithUTF8String` does a linear search. Cache results for repeated lookups.

### Idiomatic Usage

```c
// Creation
CGColor   red   = CGColorMake( 1.0, 0.0, 0.0, 1.0);
CGColor   blue  = CGColorMakeBlue();
CGColor   gray  = CGColorMakeWithGray( 0.5);
CGColor   named = CGColorMakeWithUTF8String( "goldenrod");
CGColor   hex   = CGColorMakeWithUTF8String( "#ff8844");
CGColor   hsl   = CGColorMakeWithHSL( 0.6, 0.7, 0.5);

// Manipulation
CGColor   darker      = CGColorDim( baseColor, 0.2);
CGColor   lighter     = CGColorLighten( baseColor, 0.2);
CGColor   vivid       = CGColorSaturate( baseColor, 0.3);
CGColor   muted       = CGColorDesaturate( baseColor, 0.5);
CGColor   semi        = CGColorMultiplyAlpha( color, 0.5);
CGColor   inverted    = CGColorInvertRGB( color);

// Query
if( CGColorIsOpaque( color)) { ... }
if( CGColorEqualToColor( color1, color2)) { ... }

// Text contrast
CGColor   textColor   = CGColorSuggestTextColor( backgroundColor);

// Interpolation (animation)
float   start_hsba[ 4];
float   end_hsba[ 4];
CGColorGetHSBAComponents( startColor, start_hsba);
CGColorGetHSBAComponents( endColor, end_hsba);
CGHSBAComponentsPrepareForInterpolation( start_hsba, end_hsba);
CGColor   midpoint = CGColorMakeWithInterpolatedHSBAComponents( start_hsba, end_hsba, 0.5);
// Or the convenience wrapper:
// CGColor midpoint = CGColorInterpolate( startColor, endColor, 0.5);

// Hex conversion
CGHexColor   hex   = CGColorGetHexColor( color);
CGColor      color = CGColorMakeWithHexColor( hex);
// Or: CGHexColor hex = CGHexColorMakeWithColor( color);
```

## 6. Integration Examples

### Example 1: Creating and Querying a Color

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor      color  = CGColorMakeWithRGB( 0.8, 0.2, 0.4);
   float        rgba[ 4];
   float        hsla[ 4];
   CGHexColor   hex;

   CGColorGetRGBAComponents( color, rgba);
   CGColorGetHSLAComponents( color, hsla);
   hex = CGColorGetHexColor( color);

   printf( "RGBA: %.2f, %.2f, %.2f, %.2f\n",
           rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]);
   printf( "HSLA: %.2f, %.2f, %.2f, %.2f\n",
           hsla[ 0], hsla[ 1], hsla[ 2], hsla[ 3]);
   printf( "Hex: 0x%08x\n", (unsigned int) hex);

   return( 0);
}
```

### Example 2: Named Colors and Manipulation

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor   base         = CGColorMakeWithUTF8String( "goldenrod");
   CGColor   darker       = CGColorDim( base, 0.3);
   CGColor   desaturated  = CGColorDesaturate( base, 0.5);
   CGColor   transparent  = CGColorMultiplyAlpha( base, 0.5);
   char      *name;

   name = CGColorGetCommonName( base);
   if( name)
      printf( "Color name: %s\n", name);

   printf( "Base:        r=%.2f g=%.2f b=%.2f a=%.2f\n",
           base.r, base.g, base.b, base.a);
   printf( "Darker:      r=%.2f g=%.2f b=%.2f a=%.2f\n",
           darker.r, darker.g, darker.b, darker.a);
   printf( "Desaturated: r=%.2f g=%.2f b=%.2f a=%.2f\n",
           desaturated.r, desaturated.g, desaturated.b, desaturated.a);

   return( 0);
}
```

### Example 3: HSBA Color Interpolation for Animation

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor   start        = CGColorMakeYellow();
   CGColor   end          = CGColorMakeBlue();
   float     start_hsba[ 4];
   float     end_hsba[ 4];

   CGColorGetHSBAComponents( start, start_hsba);
   CGColorGetHSBAComponents( end, end_hsba);
   CGHSBAComponentsPrepareForInterpolation( start_hsba, end_hsba);

   printf( "Start: r=%.2f g=%.2f b=%.2f a=%.2f\n",
           start.r, start.g, start.b, start.a);

   CGColor   mid = CGColorMakeWithInterpolatedHSBAComponents( start_hsba, end_hsba, 0.5);
   printf( "Mid:   r=%.2f g=%.2f b=%.2f a=%.2f\n",
           mid.r, mid.g, mid.b, mid.a);

   printf( "End:   r=%.2f g=%.2f b=%.2f a=%.2f\n",
           end.r, end.g, end.b, end.a);

   return( 0);
}
```

### Example 4: HSL Color Theming

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

void   generate_theme( float base_hue)
{
   CGColor   primary     = CGColorMakeWithHSL( base_hue, 0.8, 0.5);
   CGColor   secondary   = CGColorMakeWithHSL( base_hue + 0.5, 0.6, 0.5);
   CGColor   accent      = CGColorMakeWithHSL( base_hue + 0.08, 0.9, 0.6);
   CGColor   background  = CGColorMakeWithHSL( base_hue, 0.1, 0.95);
   CGColor   text        = CGColorSuggestTextColor( background);

   printf( "Theme for hue %.2f:\n", base_hue);
   printf( "  Primary:    r=%.2f g=%.2f b=%.2f\n",
           primary.r, primary.g, primary.b);
   printf( "  Secondary:  r=%.2f g=%.2f b=%.2f\n",
           secondary.r, secondary.g, secondary.b);
   printf( "  Accent:     r=%.2f g=%.2f b=%.2f\n",
           accent.r, accent.g, accent.b);
   printf( "  Background: r=%.2f g=%.2f b=%.2f\n",
           background.r, background.g, background.b);
   printf( "  Text:       r=%.2f g=%.2f b=%.2f\n",
           text.r, text.g, text.b);
}

int   main( void)
{
   generate_theme( 0.6);
   return( 0);
}
```

### Example 5: Working with Hex Colors and Contrast

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor      color1  = CGColorMakeCrimson();
   CGColor      color2  = CGColorMakeWithUTF8String( "#8B4513");
   CGColor      color3  = CGColorMakeWithHexColor( 0xFF6347FF);  // Tomato
   CGHexColor   hex;

   printf( "Crimson: r=%.2f g=%.2f b=%.2f\n",
           color1.r, color1.g, color1.b);

   hex = CGColorGetHexColor( color1);
   printf( "Crimson as hex: 0x%08X\n", (unsigned int) hex);

   // Contrast check
   CGColor   textColor = CGColorSuggestTextColor( color2);
   printf( "Text color for SaddleBrown: %s\n",
           textColor.r < 0.5 ? "black" : "white");

   return( 0);
}
```

## 7. Dependencies

**Direct dependencies:**
- **mulle-hexcolor** — Provides `CGHexColor` type, `CGHexColorMakeWithRGBA`, `CGHexColorMakeWithCommonName`, `CGHexColorGetCommonName`, `CGHexColorMakeWithRandomName`, `CGHexColorMakeWithNameAtIndex`, `CGHexColorNameAtIndex`, and all `CGHexColor<ColorName>` constants.
- **mulle-c11** — C11 compatibility macros (`MULLE_C_GLOBAL`, `MULLE_C_ASSERT`, etc.)

**System dependencies:**
- **math** (`math.h`) — Required for `fmodf`, `cbrtf`, `assert`, etc.

**Transitive** (via mulle-hexcolor):
- **mulle-allocator**, **mulle-container**, etc. (part of the mulle-core dependency chain)

