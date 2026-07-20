# mulle-color Library Documentation for AI
<!-- Keywords: color, RGBA, HSL, HSV, conversion, graphics -->

## 1. Introduction & Purpose

**mulle-color** is a C library that provides color conversion and manipulation functionality for graphics applications. It defines `struct CGColor` (which is identical to `struct NVGcolor` from nanovg) as an RGBA representation where each component (red, green, blue, alpha) is a float in the range 0.0 to 1.0. The library's primary purpose is to convert between different color models (RGB, HSL, HSV, HSB, OKLab, hex format) and perform common color operations like dimming, lightening, saturation adjustments, and interpolation.

Key features include:
- Support for multiple color models: RGB, HSL (Hue-Saturation-Lightness), HSV (Hue-Saturation-Value), HSB (Hue-Saturation-Brightness), and experimental OKLab
- Hex color format (`CGHexColor`) for compact storage and convenience
- Named color constants (147+ standard HTML/CSS color names like "goldenrod", "rebeccaPurple", etc.)
- Color manipulation functions (dim, lighten, saturate, desaturate, invert)
- Color interpolation for animations
- Utility functions for determining text color contrast and transparency

This library is a component of the `mulle-gfx` umbrella project and depends on `mulle-gfx` for the `CGHexColor` type definition.

## 2. Key Concepts & Design Philosophy

### Core Concepts

1. **RGBA as the Primary Representation**: All colors are stored internally as RGBA with float components (0.0-1.0). Conversions from other color models (HSL, HSV, HSB) always result in RGBA colors.

2. **NVGcolor Compatibility**: The library defines `struct NVGcolor` if nanovg is not present, making it seamlessly compatible with nanovg-based graphics code. This allows CGColor to be used directly in drawing calls without casts.

3. **Value-Based Design**: Colors are value types (passed by value), not references. There are no lifecycle functions for colors themselves—they are simple structs that can be copied directly.

4. **Inline-First Approach**: Most functions are implemented as static inline functions in headers, allowing the compiler to optimize them away to almost nothing. This is a deliberate design choice for performance.

5. **Multiple Color Models**: The library supports conversions between RGB, HSL, HSV, HSB, and experimental OKLab, recognizing that different color models are useful for different operations (e.g., HSL for brightness adjustments, HSV for saturation).

6. **Hex Color Format**: `CGHexColor` (a `uintptr_t`) provides a compact unsigned integer representation (R G B A bytes, where R is shifted by 24 bits). This is more convenient for coding and smaller in storage than RGBA floats.

### Design Philosophy

- **Trust the Optimizer**: The library relies on modern C compilers (gcc, clang) to optimize inline functions effectively.
- **Minimal Abstractions**: Direct struct access to `.r`, `.g`, `.b`, `.a` fields is allowed and common.
- **Lossy Conversions Are Acceptable**: Conversions between color models (especially HSL↔RGB and HSB↔RGB) are intentionally lossy. Colors should be kept in the appropriate model for manipulation, then converted to RGBA for rendering.
- **Standards Compliance**: The library aims to use standard color models (e.g., HSL/HSV match Wikipedia definitions) and includes 147+ named colors matching CSS/HTML standards.

## 3. Core API & Data Structures

### 3.1. `CGColor.h` - Core Color Type and RGBA Operations

#### `struct CGColor` (identical to `struct NVGcolor`)
```c
struct NVGcolor {
   union {
      float   rgba[4];
      struct {
         float  r, g, b, a;
      };
   };
};
typedef struct NVGcolor  CGColor;
```

- **Purpose**: The fundamental color type representing RGBA values.
- **Key Fields**: 
  - `.r`, `.g`, `.b`, `.a` - Direct component access (each 0.0-1.0)
  - `.rgba[4]` - Array access to components
- **Lifecycle**: No lifecycle functions needed (value type). Simply declare and initialize.

#### Color Creation Functions

**Basic RGBA Creation:**
- `CGColor CGColorMake(float r, float g, float b, float a)` - Primary color constructor
- `CGColor CGColorMakeWithRGBA(float r, float g, float b, float a)` - Explicit RGBA constructor (same as CGColorMake)
- `CGColor CGColorMakeWithRGB(float r, float g, float b)` - Creates opaque color (alpha=1.0)
- `CGColor CGColorMakeWithRGBAComponents(float rgba[4])` - Create from array
- `CGColor CGColorMakeWithRGBComponents(float rgb[3])` - Create opaque from array

**Byte-Based Creation (0-255 range):**
- `CGColor CGColorMakeWithRGBABytes(unsigned char r, g, b, a)` - Create from byte values
- `CGColor CGColorMakeWithRGBBytes(unsigned char r, g, b)` - Create opaque from bytes
- `CGColor CGColorMakeWithRGBAByteComponents(unsigned char rgba[4])` - From byte array
- `CGColor CGColorMakeWithRGBByteComponents(unsigned char rgb[3])` - Opaque from byte array

**Grayscale Creation:**
- `CGColor CGColorMakeWithGray(float gray)` - Opaque grayscale (0.0=black, 1.0=white)
- `CGColor CGColorMakeWithGrayByte(unsigned char gray)` - Opaque grayscale from byte
- `CGColor CGColorMakeWithGrayAlpha(float gray, float alpha)` - Grayscale with alpha
- `CGColor CGColorMakeWithGrayAlphaBytes(unsigned char gray, unsigned char alpha)` - Grayscale bytes

**Hex Color Creation:**
- `CGColor CGColorMakeWithHexColor(CGHexColor color)` - Convert from hex format

**HSL Creation:**
- `CGColor CGColorMakeWithHSLA(float h, float s, float l, float a)` - H,S,L,A all in [0,1]
- `CGColor CGColorMakeWithHSL(float h, float s, float l)` - Opaque HSL (alpha=1.0)
- `CGColor CGColorMakeWithHSLAComponents(float hsla[4])` - From array
- `CGColor CGColorMakeWithHSLComponents(float hsl[3])` - Opaque from array

**HSV Creation:**
- `CGColor CGColorMakeWithHSVA(float h, float s, float v, float a)` - H,S,V,A all in [0,1]
- `CGColor CGColorMakeWithHSV(float h, float s, float v)` - Opaque HSV
- `CGColor CGColorMakeWithHSVAComponents(float hsva[4])` - From array
- `CGColor CGColorMakeWithHSVComponents(float hsv[3])` - Opaque from array

**HSB Creation (values can "overshoot" 0.0-1.0 range, useful for animation):**
- `CGColor CGColorMakeWithHSBA(float h, float s, float b, float a)` - Clamped HSB
- `CGColor CGColorMakeWithHSB(float h, float s, float b)` - Opaque HSB
- `CGColor CGColorMakeWithHSBAComponents(float hsba[4])` - From array
- `CGColor CGColorMakeWithHSBComponents(float hsb[3])` - Opaque from array

**Experimental OKLab Creation:**
- `CGColor CGColorMakeWithOKLabComponents(float oklab[4])` - From OKLab array [L,M,S,A]
- `CGColor CGColorMakeWithOKLab(float l, float m, float s, float a)` - From OKLab components

**Random Color Creation:**
- `CGColor CGColorMakeRandom(CGHexColor color, CGHexColor mask)` - Random with mask
- `CGColor CGColorMakeRandomOpaque(void)` - Random opaque RGB
- `CGColor CGColorMakeRandomHueOpaque(void)` - Random fully saturated hue
- `CGColor CGColorMakeRandomHueOpaqueMinMax(float min, float max)` - Random hue in range

#### Color Information Functions

**Component Getters:**
- `int CGColorGetNumberOfComponents(CGColor color)` - Always returns 4
- `void CGColorGetRGBAComponents(CGColor color, float rgba[4])` - Extract RGBA
- `float CGColorGetAlpha(CGColor color)` - Get alpha component
- `float CGColorGetGray(CGColor color)` - Compute weighted grayscale (ITU-R BT.709)
- `void CGColorGetHSLAComponents(CGColor color, float hsla[4])` - Extract HSLA
- `void CGColorGetHSVAComponents(CGColor color, float hsva[4])` - Extract HSVA
- `void CGColorGetHSBAComponents(CGColor color, float hsba[4])` - Same as GetHSVAComponents
- `void CGColorGetOKLabComponents(CGColor color, float lmsa[4])` - Extract OKLab

**Hex Format:**
- `CGHexColor CGColorGetHexColor(CGColor color)` - Convert to hex format

#### Color Testing Functions

**Transparency Tests:**
- `int CGAlphaIsTransparent(float a)` - Test if alpha is transparent (< threshold)
- `int CGAlphaIsOpaque(float a)` - Test if alpha is opaque (>= threshold)
- `int CGAlphaIsTransparentWithBitDepth(float a, unsigned int depth)` - With custom depth
- `int CGAlphaIsOpaqueWithBitDepth(float a, unsigned int depth)` - With custom depth
- `int CGColorIsTransparent(CGColor color)` - Test color transparency
- `int CGColorIsOpaque(CGColor color)` - Test color opacity
- `int CGSaturationIsDesaturated(float a)` - Test if saturation is near zero

**Comparison:**
- `int CGColorEqualToColor(CGColor color, CGColor other)` - Exact bitwise equality
- `int CGColorCompare(CGColor color, CGColor otherColor)` - Sorting comparison (visual ordering)

#### Color Manipulation Functions

**Alpha Operations:**
- `CGColor CGColorBySettingAlpha(CGColor color, float alpha)` - Set alpha value
- `CGColor CGColorSetAlpha(CGColor color, float alpha)` - Same as BySettingAlpha
- `CGColor CGColorAddAlpha(CGColor color, float alpha)` - Add to alpha
- `CGColor CGColorSubtractAlpha(CGColor color, float alpha)` - Subtract from alpha
- `CGColor CGColorMultiplyAlpha(CGColor color, float alpha)` - Multiply alpha

**Brightness Operations (uses HSL internally, lossy):**
- `CGColor CGColorDim(CGColor color, float value)` - Decrease lightness by value
- `CGColor CGColorLighten(CGColor color, float value)` - Increase lightness by value

**Saturation Operations (uses HSL internally):**
- `CGColor CGColorByMultiplingSaturation(CGColor color, float factor)` - Multiply saturation
- `CGColor CGColorDesaturate(CGColor color, float value)` - Reduce saturation (multiply by 1-value)
- `CGColor CGColorSaturate(CGColor color, float value)` - Increase saturation (multiply by 1+value)

**Inversion:**
- `CGColor CGColorInvertRGB(CGColor color)` - Invert RGB, keep alpha
- `CGColor CGColorInvertRGBA(CGColor color)` - Invert RGBA

**Utility:**
- `CGColor CGColorSuggestTextColor(CGColor color)` - Returns black or white for optimal contrast
- `CGColor CGColorEnsureContrastWithColor(CGColor color, CGColor otherColor)` - Adjust for contrast
- `CGColor CGColorEnsureContrastWithColorAndMargin(CGColor color, CGColor otherColor, float margin)` - Adjust with custom margin

### 3.2. `CGColorNames.h` - Named Colors

#### Functions
- `CGColor CGColorMakeWithUTF8String(char *s)` - Parse color from hex string (#fff, #ffffff, #ffffffff) or name ("goldenrod")
- `char *CGColorGetCommonName(CGColor color)` - Get name for color (if it matches a named color)
- `CGColor CGColorMakeWithRandomName(void)` - Create random named color
- `CGColor CGColorMakeWithNameAtIndex(unsigned int index)` - Get color by index
- `char *CGColorNameAtIndex(unsigned int index)` - Get name by index

These functions rely on `CGHexColor` functions from mulle-hexcolor (`CGHexColorMakeWithRandomName`, `CGHexColorMakeWithNameAtIndex`, `CGHexColorNameAtIndex`).

### 3.3. `CGColorConstants.h` - Predefined Colors

This header provides macros and inline functions for 147+ standard HTML/CSS color names.

#### Macro Patterns

**Data Macros (for static initializers):**
- `CGColorDataWithHexColor(hex)` - Initialize from hex value
- `CGColorDataWithRGBA(r,g,b,a)` - Initialize from RGBA floats
- `CGColorDataWithRGBAComponents(rgba)` - Initialize from array
- `CGColorData<ColorName>` - e.g., `CGColorDataRed`, `CGColorDataGoldenrod`

**Function Macros:**
- `CGColor CGColorMake<ColorName>(void)` - e.g., `CGColorMakeRed()`, `CGColorMakeGoldenrod()`

#### Standard Named Colors (Partial List)
Red, Green, Blue, Yellow, Cyan, Magenta, Black, White, Gray, Silver, Maroon, Olive, Navy, Purple, Teal, Aqua, Lime, Fuchsia, Goldenrod, Crimson, Indigo, DarkSlateGray, LightSkyBlue, PaleVioletRed, RebeccaPurple, etc.

#### Special Colors
- `CGColorMakeTransparent()` / `CGColorMakeClear()` - Fully transparent (0x00000000)
- `CGColorMakePersianBlue()` - Persian blue (0x005ca9ff)

#### Bob Ross Color Palette
Special constants for painting-related colors: AlizarinCrimson, BrightRed, CadmiumYellow, DarkSienna, IndianYellow, MidnightBlack, PhthaloBlue, PhthaloGreen, PrussianBlue, SapGreen, TitaniumWhite, VanDykeBrown, YellowOchre

### 3.4. `CGColorDiff.h` - Color Differences and Interpolation

#### `struct CGColorDiff`
```c
typedef struct CGColorDiff {
   float  v[4];
} CGColorDiff;
```

- **Purpose**: Represents a color difference or delta, same size as CGColor but semantically distinct.
- **Usage**: Used for additive color interpolation and animation.

#### Color Difference Operations

**Creation:**
- `CGColorDiff CGColorDiffMake(float v0, float v1, float v2, float v3)` - Create diff from components
- `CGColorDiff CGColorDiffMakeWithComponents(float value[4])` - Create from array
- `#define CGColorDiffZero` - Zero difference constant

**Arithmetic:**
- `CGColorDiff CGColorDiffAdd(CGColorDiff a, CGColorDiff b)` - Add two diffs
- `CGColorDiff CGColorDiffSubtract(CGColorDiff a, CGColorDiff b)` - Subtract diffs
- `CGColor CGColorAddDiff(CGColor a, CGColorDiff b)` - Apply diff to color

#### Interpolation Functions

**HSBA Interpolation (recommended for smooth transitions):**
- `CGColor CGColorMakeWithInterpolatedHSBAComponents(float hsba_start[4], float hsba_end[4], double x)` - Interpolate in HSB space
- `void CGHSBAComponentsPrepareForInterpolation(float start[4], float end[4])` - Prepare HSBA values for smooth interpolation (handles hue wrapping and saturation/transparency adjustments)

**RGBA Interpolation:**
- `CGColor CGColorInterpolate(CGColor start, CGColor end, double x)` - Linear RGBA interpolation (0.0 ≤ x ≤ 1.0)
- `CGColorDiff CGColorInterpolateAdditive(CGColor start, CGColor end, double x)` - Additive interpolation

#### Union Type
```c
union CGColorOrColorDiff {
   CGColor       color;
   CGColorDiff   diff;
};
```
- Allows storing either a color or a diff in the same memory location.

## 4. Performance Characteristics

### Time Complexity

- **Color Creation/Conversion**: O(1) for all operations. Most are simple arithmetic inline functions.
- **HSL/HSV Conversions**: O(1) with trigonometric-free algorithms using conditional logic.
- **Color Comparison**: O(1) - uses `memcmp` for 16 bytes.
- **Named Color Lookup**: O(n) linear search through ~147 color names in mulle-hexcolor (not optimized for performance, typically used for initialization).

### Memory Characteristics

- **`CGColor`**: 16 bytes (4 floats)
- **`CGHexColor`**: sizeof(uintptr_t) - typically 4 or 8 bytes (platform dependent)
- **`CGColorDiff`**: 16 bytes (same as CGColor)

### Thread Safety

- **Not Thread-Safe for Mutation**: Color values themselves are not protected, but since they are typically passed by value and are immutable in practice, concurrent reads are safe.
- **No Global State**: The library is stateless except for named color constants (read-only).
- **No Locking Required**: All functions are pure or side-effect-free.

### Performance Notes

1. **Inline Functions**: Most operations compile to a few CPU instructions.
2. **Compiler Optimization Required**: This library *requires* an optimizing compiler (gcc -O2/-O3 or clang) to achieve good performance.
3. **Lossy Conversions**: HSL/HSV conversions are intentionally lossy and involve multiple conditional branches. Keep colors in the appropriate model for manipulation to avoid repeated conversions.
4. **No Heap Allocations**: All operations are stack-based.

## 5. AI Usage Recommendations & Patterns

### Best Practices

1. **Always Use Creation Functions**: Never manually initialize CGColor structs; use `CGColorMake...` functions which include assertions for valid ranges.

2. **Prefer RGBA for Storage and Rendering**: Store final colors in RGBA format. Only convert to HSL/HSV/HSB when performing specific operations like brightness/saturation adjustments.

3. **Use Hex Format for Constants**: When defining color constants in code, use `CGHexColor` or the `CGColorMake<Name>()` functions for readability and compactness.

4. **Opaque Colors**: If alpha is always 1.0, use the RGB variants (e.g., `CGColorMakeWithRGB`) instead of RGBA for clarity.

5. **Interpolation**: For smooth color transitions in animations, use HSBA interpolation (`CGColorMakeWithInterpolatedHSBAComponents` with `CGHSBAComponentsPrepareForInterpolation`) rather than RGBA interpolation.

6. **Direct Field Access**: Accessing `.r`, `.g`, `.b`, `.a` directly is idiomatic and encouraged.

### Common Pitfalls

1. **Range Violations**: All float components must be 0.0-1.0. The library includes assertions but these may be disabled in release builds. Always validate inputs.

2. **Lossy Conversions**: Converting RGB→HSL→RGB is lossy. Do not round-trip conversions expecting exact equality.

3. **Hue Wraparound**: Hue values 0.0 and 1.0 represent the same color (red). Be aware when interpolating or comparing hues.

4. **Transparency Thresholds**: `CGAlphaIsOpaque` and `CGAlphaIsTransparent` use bit-depth-based thresholds (default 16-bit), not exact 0.0/1.0 comparisons.

5. **No Memory Management**: CGColor is a value type. Do not attempt to free, retain, or release colors.

6. **Named Color Lookup Performance**: `CGColorMakeWithUTF8String` does a linear search. Cache results if calling repeatedly with the same names.

### Idiomatic Usage

**Creating Colors:**
```c
// Simple opaque colors
CGColor red   = CGColorMake( 1.0, 0.0, 0.0, 1.0);
CGColor blue  = CGColorMakeBlue();
CGColor gray  = CGColorMakeWithGray( 0.5);

// From hex strings or names
CGColor custom = CGColorMakeWithUTF8String( "goldenrod");
CGColor hex    = CGColorMakeWithUTF8String( "#ff8844");

// From HSL (useful for UI theming)
CGColor theme  = CGColorMakeWithHSL( 0.6, 0.7, 0.5);  // blue-ish
```

**Manipulating Colors:**
```c
// Darken/lighten
CGColor darker  = CGColorDim( baseColor, 0.2);
CGColor lighter = CGColorLighten( baseColor, 0.2);

// Saturation
CGColor vivid  = CGColorSaturate( baseColor, 0.3);    // +30% saturation
CGColor muted  = CGColorDesaturate( baseColor, 0.5);  // -50% saturation

// Alpha
CGColor semi = CGColorMultiplyAlpha( color, 0.5);
```

**Testing Colors:**
```c
if( CGColorIsOpaque( color))
{
   // render without blending
}

if( CGColorEqualToColor( color1, color2))
{
   // exact match
}
```

**Interpolation for Animation:**
```c
// In HSBA space (smoother)
float start_hsba[ 4];
float end_hsba[ 4];
CGColorGetHSBAComponents( startColor, start_hsba);
CGColorGetHSBAComponents( endColor, end_hsba);
CGHSBAComponentsPrepareForInterpolation( start_hsba, end_hsba);

double t = 0.5;  // halfway
CGColor midpoint = CGColorMakeWithInterpolatedHSBAComponents( start_hsba, end_hsba, t);
```

## 6. Integration Examples

### Example 1: Creating and Querying a Color

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor      color;
   float        rgba[ 4];
   float        hsla[ 4];
   CGHexColor   hex;
   
   // Create a color from RGB
   color = CGColorMakeWithRGB( 0.8, 0.2, 0.4);
   
   // Get components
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

### Example 2: Using Named Colors and Manipulation

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor   base;
   CGColor   darker;
   CGColor   desaturated;
   CGColor   transparent;
   char      *name;
   
   // Create from name
   base = CGColorMakeWithUTF8String( "goldenrod");
   
   // Manipulate
   darker      = CGColorDim( base, 0.3);
   desaturated = CGColorDesaturate( base, 0.5);
   transparent = CGColorMultiplyAlpha( base, 0.5);
   
   // Check if we have a named color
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

### Example 3: Color Interpolation for Animation

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

void   print_color( CGColor color)
{
   printf( "r=%.2f g=%.2f b=%.2f a=%.2f\n", 
           color.r, color.g, color.b, color.a);
}

int   main( void)
{
   CGColor   start;
   CGColor   end;
   CGColor   mid;
   float     start_hsba[ 4];
   float     end_hsba[ 4];
   
   // Colors to interpolate
   start = CGColorMakeYellow();
   end   = CGColorMakeBlue();
   
   // Prepare for HSBA interpolation (smoother than RGBA)
   CGColorGetHSBAComponents( start, start_hsba);
   CGColorGetHSBAComponents( end, end_hsba);
   CGHSBAComponentsPrepareForInterpolation( start_hsba, end_hsba);
   
   printf( "Start: ");
   print_color( start);
   
   // Interpolate at 50%
   mid = CGColorMakeWithInterpolatedHSBAComponents( start_hsba, end_hsba, 0.5);
   printf( "Mid:   ");
   print_color( mid);
   
   printf( "End:   ");
   print_color( end);
   
   return( 0);
}
```

### Example 4: Working with Hex Colors and Constants

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor      color1;
   CGColor      color2;
   CGColor      color3;
   CGHexColor   hex;
   
   // Use predefined constants
   color1 = CGColorMakeCrimson();
   
   // Create from hex string
   color2 = CGColorMakeWithUTF8String( "#8B4513");
   
   // Create from hex value directly
   hex    = 0xFF6347FF;  // Tomato color
   color3 = CGColorMakeWithHexColor( hex);
   
   printf( "Crimson: r=%.2f g=%.2f b=%.2f\n", 
           color1.r, color1.g, color1.b);
   printf( "SaddleBrown: r=%.2f g=%.2f b=%.2f\n", 
           color2.r, color2.g, color2.b);
   printf( "Tomato: r=%.2f g=%.2f b=%.2f\n", 
           color3.r, color3.g, color3.b);
   
   // Convert back to hex
   hex = CGColorGetHexColor( color1);
   printf( "Crimson as hex: 0x%08X\n", (unsigned int) hex);
   
   return( 0);
}
```

### Example 5: HSL Color Theming

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

// Generate a color theme based on a base hue
void   generate_theme( float base_hue)
{
   CGColor   primary;
   CGColor   secondary;
   CGColor   accent;
   CGColor   background;
   CGColor   text;
   
   // Primary color: saturated, medium lightness
   primary = CGColorMakeWithHSL( base_hue, 0.8, 0.5);
   
   // Secondary: complementary hue
   secondary = CGColorMakeWithHSL( base_hue + 0.5, 0.6, 0.5);
   
   // Accent: analogous hue, more vivid
   accent = CGColorMakeWithHSL( base_hue + 0.08, 0.9, 0.6);
   
   // Background: low saturation, high lightness
   background = CGColorMakeWithHSL( base_hue, 0.1, 0.95);
   
   // Text: suggest contrasting color
   text = CGColorSuggestTextColor( background);
   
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
   // Blue theme
   generate_theme( 0.6);
   
   return( 0);
}
```

### Example 6: Testing Color Properties

```c
#include <mulle-color/mulle-color.h>
#include <stdio.h>

int   main( void)
{
   CGColor   color;
   CGColor   transparent;
   CGColor   semi;
   
   color       = CGColorMakeRed();
   transparent = CGColorMakeTransparent();
   semi        = CGColorMakeWithRGBA( 1.0, 0.0, 0.0, 0.5);
   
   printf( "Red is opaque: %s\n", 
           CGColorIsOpaque( color) ? "yes" : "no");
   printf( "Red is transparent: %s\n", 
           CGColorIsTransparent( color) ? "yes" : "no");
   
   printf( "Transparent is opaque: %s\n", 
           CGColorIsOpaque( transparent) ? "yes" : "no");
   printf( "Transparent is transparent: %s\n", 
           CGColorIsTransparent( transparent) ? "yes" : "no");
   
   printf( "Semi-transparent alpha: %.2f\n", 
           CGColorGetAlpha( semi));
   
   // Compare colors
   if( CGColorEqualToColor( color, CGColorMakeRed()))
      printf( "Colors match!\n");
   
   return( 0);
}
```

## 7. Dependencies

**Direct dependencies:**
- **mulle-gfx** - Parent umbrella project that provides `CGHexColor` type and related functions (via mulle-hexcolor sub-component)

**Transitive dependencies** (via mulle-gfx):
- **mulle-c11** - C11 compatibility layer
- **mulle-core** - Core C library (amalgamation of multiple mulle-c libraries)

**System dependencies:**
- **math.h** - Standard C math library (for `fmodf`, `roundf`, etc.)

**Note**: The library is designed to work with mulle-sde build system but can be integrated into other build systems by ensuring mulle-gfx headers are available in the include path.
