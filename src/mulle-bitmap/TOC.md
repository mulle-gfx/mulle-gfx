# mulle-bitmap Library Documentation for AI
<!-- Keywords: bitmap, integer, graphics, conversion, encoding, format, pixels -->

## 1. Introduction & Purpose

mulle-bitmap is a library for describing and handling bitmaps using integer values. It provides data structures for representing uncompressed bitmaps in memory, along with utilities for format conversion, basic I/O operations, and pixel manipulation. The library is designed to work with integer-based coordinates and dimensions, distinguishing it from floating-point graphics libraries like mulle-geometry. It includes support for various pixel encodings (RGBA, RGB, monochrome, both byte and float-based), basic bitmap format conversions (though intentionally inefficient as fallback code), and a simple BMP file format writer for debugging purposes. mulle-bitmap is part of the mulle-gfx family and depends on mulle-core for memory allocation and basic C utilities.

## 2. Key Concepts & Design Philosophy

- **Integer-Based Coordinates**: All position and size values use `NSInteger` to avoid overflow issues with unsigned types in algorithms (e.g., `w - 2` when `w = 1`).
- **Pixel-Based vs. Byte-Based**: Sizes are measured in pixels, while stride is measured in bytes. This distinction is critical for memory layout calculations.
- **Separation of Concerns**: `struct CGBitmapInfo` describes bitmap metadata (size, stride, encoding) without owning data, while `struct CGBitmap` combines info with actual pixel data and optional allocator.
- **Encoding Flexibility**: The `CGBitmapEncoding` type is a bitfield that describes pixel format (color space, component count, data type, flip status) allowing the library to handle multiple formats generically.
- **FlipY Coordinate System**: Bitmaps can be stored with Y-axis flipped (common for OpenGL textures vs. traditional image formats).
- **Fallback Conversions**: Format conversion uses stb_image_resize2 internally and is intentionally simple/inefficient - intended as fallback, not production conversion.
- **Static vs. Dynamic**: Bitmaps can reference static memory (allocator=NULL) or own dynamically allocated memory.
- **Allocator Pattern**: Follows mulle-sde pattern of passing explicit allocators for memory management.

## 3. Core API & Data Structures

### 3.1. `CGBitmap.h` - Core Bitmap Types

#### `struct CGPixelPoint`
- **Purpose:** Represents a pixel position in 2D space using integer coordinates.
- **Key Fields:** 
  - `NSInteger x` - horizontal coordinate
  - `NSInteger y` - vertical coordinate
- **Creation Functions:**
  - `CGPixelPointMake(x, y)` - creates a point
  - `CGPixelPointData(x, y)` - compound literal initializer
  - `CGPixelPointZero` - predefined zero point
- **Operations:**
  - `CGPixelPointEqualToPixelPoint(a, b)` - equality comparison

#### `struct CGPixelSize`
- **Purpose:** Represents bitmap dimensions in pixels.
- **Key Fields:**
  - `NSInteger width` - horizontal size (must be >= 0)
  - `NSInteger height` - vertical size (must be >= 0)
- **Creation Functions:**
  - `CGPixelSizeMake(w, h)` - creates a size with assertions
  - `CGPixelSizeData(w, h)` - compound literal initializer
  - `CGPixelSizeZero` - predefined zero size
- **Operations:**
  - `CGPixelSizeEqualToPixelSize(a, b)` - equality comparison

#### `struct CGPixelRect`
- **Purpose:** Represents a rectangular region in pixel space.
- **Key Fields:**
  - `struct CGPixelPoint origin` - top-left corner
  - `struct CGPixelSize size` - dimensions
- **Creation Functions:**
  - `CGPixelRectMake(x, y, w, h)` - creates a rectangle
  - `CGPixelRectData(x, y, w, h)` - compound literal initializer
  - `CGPixelRectZero` - predefined zero rectangle
  - `CGPixelRectNull` - predefined null/invalid rectangle
- **Operations:**
  - `CGPixelRectIntersection(r1, r2)` - computes intersection
  - `CGPixelRectUnion(r1, r2)` - computes bounding union

#### `CGBitmapEncoding` (typedef of `uintptr_t`)
- **Purpose:** Encodes pixel format information in a single integer value using bitfields.
- **Bitfield Layout:**
  ```
  | pppppp | xxxxffffobbbtnnn | ssssssss |
  | bits   | meaning          | bytes    |
  p: palette size (bits 24-29)
  x: unused (bits 16-19)
  f: color space/format (bits 12-15) - 0=RGB, 1=HSV
  o: flip flag (bit 11) - 0=normal, 1=Y-flipped
  b: component size (bits 8-10) - 0=char/float, 1=int16/double, 2=int32, 3=int64
  t: type flag (bit 7) - 0=integer, 1=floating-point
  n: color component count (bits 4-6) - 1=mono, 3=RGB, 4=RGBA, 0=palette
  s: pixel size in bytes (bits 0-7)
  ```
- **Common Encodings:**
  - `CGBitmapEncodingRGBABytes` - RGBA, 4 bytes per pixel (main format)
  - `CGBitmapEncodingFlipYRGBABytes` - RGBA flipped Y-axis
  - `CGBitmapEncodingRGBAFloats` - RGBA, 4 floats per pixel
  - `CGBitmapEncodingFlipYRGBAFloats` - RGBA floats flipped
  - `CGBitmapEncodingRGBBytes` - RGB, 3 bytes per pixel
  - `CGBitmapEncodingFlipYRGBBytes` - RGB flipped
  - `CGBitmapEncodingMonochromeBytes` - grayscale, 1 byte per pixel
  - `CGBitmapEncodingFlipYMonochromeBytes` - grayscale flipped
  - `CGBitmapEncodingUnknown` - invalid/unknown encoding (value 0)
- **Query Functions:**
  - `CGBitmapEncodingGetNumberOfColorComponents(e)` - returns 0-4 (0 for palette)
  - `CGBitmapEncodingGetSizeOfComponent(e)` - returns sizeof(char), sizeof(float), etc.
  - `CGBitmapEncodingGetPixelSize(e)` - total bytes per pixel
  - `CGBitmapEncodingHasAlpha(e)` - true if 4 components
  - `CGBitmapEncodingHasPalette(e)` - true if 0 components
  - `CGBitmapEncodingGetPaletteSize(e)` - palette entry count
  - `CGBitmapEncodingIsFlipped(e)` - true if Y-flipped
  - `CGBitmapEncodingIsFP(e)` - true if floating-point
  - `CGBitmapEncodingGetColorSpace(e)` - 0=RGB, 1=HSV, etc.
- **Convenience Predicates:**
  - `CGBitmapEncodingIsRGBABytes(e)` - includes both normal and flipped
  - `CGBitmapEncodingIsRGBAFloats(e)` - includes both normal and flipped
  - `CGBitmapEncodingIsRGBA(e)` - any RGBA format
  - `CGBitmapEncodingIsMonochromeBytes(e)` - includes both normal and flipped
  - `CGBitmapEncodingIsMonochromeFloats(e)` - includes both normal and flipped
  - `CGBitmapEncodingIsMonochrome(e)` - any monochrome format
- **Manipulation Functions:**
  - `CGBitmapEncodingByFlipping(e)` - toggles flip bit
  - `CGBitmapEncodingByRemovingFlipping(e)` - clears flip bit
  - `CGBitmapEncodingCompareColorQuality(a, b)` - returns -1/0/1 based on color depth
- **String Conversion:**
  - `CGBitmapEncodingUTF8String(encoding)` - returns human-readable string

#### `struct CGBitmapInfo`
- **Purpose:** Describes bitmap properties without owning pixel data.
- **Key Fields:**
  - `struct CGPixelSize size` - dimensions in pixels
  - `NSInteger stride` - bytes per scanline (may be negative for bottom-up bitmaps)
  - `CGBitmapEncoding encoding` - pixel format
- **Lifecycle Functions:**
  - `CGBitmapInfoMake(size, stride, encoding)` - creates info, auto-calculates stride if 0
  - `CGBitmapInfoMakeWH(w, h, stride, encoding)` - convenience with explicit width/height
  - `CGBitmapInfoMakeWHRGBABytes(w, h)` - shortcut for common RGBA format
  - `CGBitmapInfoData(width, height, stride, encoding)` - compound literal initializer
  - `CGBitmapInfoNull` - predefined null/invalid info
- **Query Functions:**
  - `CGBitmapInfoGetSize(info)` - returns size struct
  - `CGBitmapInfoGetStride(info)` - returns stride in bytes
  - `CGBitmapInfoGetEncoding(info)` - returns encoding
  - `CGBitmapInfoGetAllocationLength(info)` - returns total bytes needed (abs(stride * height))
  - `CGBitmapInfoGetLineLength(info)` - returns bytes per line without padding
  - `CGBitmapInfoGetLineByteOffset(info, y)` - computes byte offset for scanline y
  - `CGBitmapInfoGetByteOffset(info, point)` - computes byte offset for pixel at point
- **Comparison:**
  - `CGBitmapInfoEqualToBitmapInfo(a, b)` - bitwise equality
- **Pointer Arithmetic:**
  - `CGBitmapInfoGetLineBytes(info, y, bytes)` - returns pointer to scanline y
  - `CGBitmapInfoGetPixelBytes(info, origin, bytes)` - returns pointer to pixel at origin
  - `CGBitmapInfoGetPreviousLineBytes(info, curr)` - moves pointer up one scanline
  - `CGBitmapInfoGetNextLineBytes(info, curr)` - moves pointer down one scanline

#### `struct CGBitmap`
- **Purpose:** Represents an actual bitmap in memory with ownership semantics.
- **Key Fields:**
  - `void *bytes` - pointer to pixel data (NULL if invalid)
  - `struct CGBitmapInfo info` - bitmap metadata
  - `struct mulle_allocator *allocator` - memory allocator (NULL means static/non-owned)
- **Lifecycle Functions:**
  - `CGBitmapMake(bytes, info, allocator)` - creates bitmap referencing existing memory
  - `CGBitmapInit(p, bytes, info, allocator)` - initializes existing struct
  - `CGBitmapDone(bitmap)` - frees bytes if allocator is non-NULL (value semantics)
  - `_CGBitmapDone(p)` - frees bytes if allocator is non-NULL (pointer semantics)
  - `CGBitmapData(bytes, info, allocator)` - compound literal initializer
  - `CGBitmapNull` - predefined null/invalid bitmap
  - `CGBitmapStaticRGBABytesData(bytes, w, h)` - creates static RGBA bitmap
- **Validation:**
  - `CGBitmapIsNull(bitmap)` - checks if bytes pointer is NULL
- **Query Functions:**
  - `CGBitmapGetSize(bitmap)` - returns pixel dimensions
  - `_CGBitmapGetSize(p)` - pointer version
  - `CGBitmapGetWidth(bitmap)` - returns width
  - `CGBitmapGetHeight(bitmap)` - returns height
  - `CGBitmapGetStride(bitmap)` - returns stride in bytes
  - `CGBitmapGetEncoding(bitmap)` - returns encoding
  - `_CGBitmapGetEncoding(p)` - pointer version
  - `CGBitmapGetBitmapInfo(bitmap)` - returns info struct
  - `CGBitmapGetAllocator(bitmap)` - returns allocator pointer
  - `CGBitmapGetBytes(bitmap)` - returns raw pixel data pointer
  - `CGBitmapGetLineLength(bitmap)` - returns bytes per line without padding
  - `_CGBitmapGetLineLength(p)` - pointer version
  - `CGBitmapGetAllocationLength(bitmap)` - returns total bytes
- **Pointer Access:**
  - `CGBitmapGetLineBytes(bitmap, y)` - returns pointer to scanline y
  - `_CGBitmapGetLineBytes(p, y)` - pointer version
  - `CGBitmapGetPixelBytes(bitmap, point)` - returns pointer to pixel at point
  - `_CGBitmapGetPixelBytes(p, point)` - pointer version
- **Type Predicates:**
  - `CGBitmapHasRGBABytesEncoding(bitmap)` - checks for RGBA byte format
  - `_CGBitmapHasRGBABytesEncoding(p)` - pointer version
  - `CGBitmapHasMonochromeByteEncoding(bitmap)` - checks for monochrome format
  - `_CGBitmapHasMonochromeByteEncoding(p)` - pointer version
- **Conversion:**
  - `CGBitmapNeedsConversion(bitmap, info)` - checks if conversion is needed
  - `CGBitmapConvert(image, dstInfo, allocator)` - converts bitmap to new format/size (always allocates)
  - `CGBitmapCopy(image, allocator)` - duplicates bitmap with same format
- **Pixel Operations:**
  - `_CGBitmapGetPixelRGBAFloatComponents(bitmap, point, rgba[4])` - reads pixel as RGBA floats
  - `CGBitmapColorAverage1x1AtPoint(bitmap, x, y, rgba[4])` - samples color with bilinear filtering

### 3.2. `CGBitmap+BMP.h` - BMP File Format I/O

#### Low-Level BMP Writing Functions
- **Purpose:** Direct BMP file writing for debugging purposes, not production image I/O.
- **Functions:**
  - `bmp_rgba32_write_file(filename, image, width, height, stridebytes)` - writes RGBA to BMP file
  - `bmp_grayscale_write_file(filename, image, width, height, stridebytes)` - writes grayscale to BMP
  - `bmpfile_write_rgba32_header(fp, width, height)` - writes BMP header to FILE*
  - `bmpfile_write_rgba32_bitmap(fp, bitmap, width, height, stridebytes)` - writes RGBA data to FILE*
  - `bmpfile_write_grayscale_bitmap(fp, bitmap, width, height, stridebytes)` - writes grayscale data to FILE*

#### High-Level CGBitmap BMP Functions
- **Functions:**
  - `CGBitmapWriteToBMPFile(bitmap, filename)` - writes CGBitmap to BMP file, handles format conversion
  - `CGBitmapDump(bitmap)` - debug utility, writes to auto-numbered file `./bitmap-0000.bmp`

### 3.3. `CGBitmap+STBImage.h` - Image Loading via stb_image

#### Image Loading Functions
- **Purpose:** Load images from various formats (PNG, JPEG, etc.) using stb_image library.
- **Functions:**
  - `CGBitmapInitWithContentsOfFile(bitmap, filename)` - loads image from file path
  - `_CGBitmapInitWithFILE(bitmap, fp)` - loads image from FILE* stream
  - `CGBitmapInitWithFileBytes(bitmap, bytes, length)` - loads image from memory buffer
- **Notes:** 
  - These initialize an existing CGBitmap struct pointer
  - Memory is allocated using `mulle_stb_allocator`
  - Use `CGBitmapDone()` to free loaded images

#### Global Allocators
- `mulle_stb_allocator` - allocator used by stb_image for loading
- `mulle_stbir_allocator` - allocator used by stb_image_resize2 for resizing

## 4. Performance Characteristics

- **CGBitmapEncoding Operations:** O(1) bitfield manipulation, inline functions with no branches in common cases.
- **Bitmap Info Calculations:** O(1) pointer arithmetic for offset calculations, no memory allocation.
- **CGBitmapConvert:** O(width × height) pixel conversion using stb_image_resize2. Intentionally unoptimized fallback code. Always allocates new bitmap. For same-size format conversion, performs pixel-by-pixel read/write. For resize operations, uses bilinear filtering.
- **CGBitmapColorAverage1x1AtPoint:** O(1) bilinear interpolation with boundary clamping.
- **BMP Writing:** O(width × height) scanline-by-scanline write, no buffering optimization.
- **Image Loading:** Depends on stb_image performance, typically O(width × height × decompression complexity).
- **Thread Safety:** Not thread-safe. Bitmaps are mutable structures. External synchronization required for concurrent access. The allocators themselves may have thread-safety properties depending on implementation (mulle-allocator specific).

## 5. AI Usage Recommendations & Patterns

### Best Practices
- **Always check for CGBitmapNull:** After conversion or loading operations, verify `!CGBitmapIsNull(bitmap)`.
- **Match allocators:** Use same allocator for CGBitmapConvert that you'll use with CGBitmapDone.
- **Distinguish static vs. dynamic:** Pass NULL allocator for stack-allocated or external memory, non-NULL for owned memory.
- **Prefer value semantics:** Use `CGBitmapDone(bitmap)` over `_CGBitmapDone(&bitmap)` for consistency with mulle-sde style.
- **Check conversion needs:** Use `CGBitmapNeedsConversion()` before calling `CGBitmapConvert()` to avoid unnecessary allocation.
- **Use compound literals:** For temporary structs, use `CGPixelPointMake()`, `CGBitmapInfoData()`, etc. macros.
- **Stride handling:** Always use the stride value, don't assume `stride == width * pixelsize` (padding may exist).
- **FlipY awareness:** Check if encoding has flip bit when interfacing with graphics APIs (OpenGL uses flipped, most image formats don't).

### Common Pitfalls
- **Forgetting to call CGBitmapDone:** Memory leak if allocator is non-NULL.
- **Using freed memory:** CGBitmapConvert always allocates; don't reuse input bitmap's bytes pointer.
- **Ignoring stride vs. line length:** Stride includes padding, line length doesn't.
- **Mixing value/pointer APIs:** The `_` prefixed functions take pointers, unprefixed take values.
- **Negative dimensions:** All size values must be >= 0, checked by assertions in debug builds.
- **Out-of-bounds access:** Pixel access functions assert bounds in debug but may crash in release.
- **Encoding mismatch:** Don't assume encoding without checking; use predicate functions.
- **BMP for production:** The BMP writer is for debugging only; not optimized, limited format support.

### Idiomatic Usage
- **Initialize static bitmaps:** Use `CGBitmapStaticRGBABytesData()` for stack arrays.
- **Auto-calculate stride:** Pass 0 for stride in `CGBitmapInfoMake()` to use default.
- **Conversion pattern:** `if (CGBitmapNeedsConversion(src, dstInfo)) { dst = CGBitmapConvert(src, dstInfo, allocator); } else { dst = src; }`
- **Error handling:** Check for null after operations that can fail.
- **Memory ownership:** Make it explicit whether bitmap owns its bytes via allocator field.

## 6. Integration Examples

### Example 1: Creating and Dumping a Static RGBA Bitmap

```c
#include <mulle-bitmap/mulle-bitmap.h>

static unsigned char   pixels[ 2][ 2][ 4] =
{
   { { 0xFF, 0x00, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF } },
   { { 0x00, 0x00, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x00, 0xFF } }
};

int   main( void)
{
   struct CGBitmap   bitmap;

   bitmap = CGBitmapMake( pixels,
                          CGBitmapInfoMakeWHRGBABytes( 2, 2),
                          NULL);

   CGBitmapDump( bitmap);  // writes to ./bitmap-0000.bmp

   return( 0);
}
```

### Example 2: Loading Image and Converting Format

```c
#include <mulle-bitmap/mulle-bitmap.h>

int   main( void)
{
   struct CGBitmap        loadedBitmap;
   struct CGBitmap        convertedBitmap;
   struct CGBitmapInfo    targetInfo;

   CGBitmapInitWithContentsOfFile( &loadedBitmap, "input.png");
   if( CGBitmapIsNull( loadedBitmap))
      return( 1);

   targetInfo = CGBitmapInfoMake( CGPixelSizeMake( 256, 256),
                                  0,
                                  CGBitmapEncodingRGBBytes);

   convertedBitmap = CGBitmapConvert( loadedBitmap,
                                      targetInfo,
                                      &mulle_default_allocator);

   if( !CGBitmapIsNull( convertedBitmap))
   {
      CGBitmapWriteToBMPFile( convertedBitmap, "output.bmp");
      CGBitmapDone( convertedBitmap);
   }

   CGBitmapDone( loadedBitmap);
   return( 0);
}
```

### Example 3: Pixel-Level Access and Sampling

```c
#include <mulle-bitmap/mulle-bitmap.h>
#include <stdio.h>

int   main( void)
{
   struct CGBitmap        bitmap;
   struct CGPixelPoint    point;
   float                  rgba[ 4];
   uint8_t                *pixel;

   CGBitmapInitWithContentsOfFile( &bitmap, "texture.png");
   if( CGBitmapIsNull( bitmap))
      return( 1);

   // Direct pixel access (integer coordinates)
   point = CGPixelPointMake( 10, 20);
   pixel = CGBitmapGetPixelBytes( bitmap, point);

   // Bilinear sampling (floating-point coordinates)
   CGBitmapColorAverage1x1AtPoint( bitmap, 10.5f, 20.75f, rgba);
   printf( "Color: %.2f %.2f %.2f %.2f\n",
           rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]);

   CGBitmapDone( bitmap);
   return( 0);
}
```

### Example 4: Writing BMP File from Procedural Data

```c
#include <mulle-bitmap/mulle-bitmap.h>
#include <stdio.h>

int   main( void)
{
   struct CGBitmapInfo    info;
   struct CGBitmap        bitmap;
   uint8_t                *bytes;
   NSInteger              x;
   NSInteger              y;
   uint8_t                *pixel;

   info  = CGBitmapInfoMakeWHRGBABytes( 256, 256);
   bytes = mulle_allocator_calloc( &mulle_default_allocator,
                                   1,
                                   CGBitmapInfoGetAllocationLength( info));

   bitmap = CGBitmapMake( bytes, info, &mulle_default_allocator);

   // Generate gradient pattern
   for( y = 0; y < 256; y++)
   {
      for( x = 0; x < 256; x++)
      {
         pixel    = CGBitmapGetPixelBytes( bitmap, CGPixelPointMake( x, y));
         pixel[0] = (uint8_t) x;        // R
         pixel[1] = (uint8_t) y;        // G
         pixel[2] = (uint8_t) (x ^ y);  // B
         pixel[3] = 0xFF;               // A
      }
   }

   CGBitmapWriteToBMPFile( bitmap, "gradient.bmp");
   CGBitmapDone( bitmap);

   return( 0);
}
```

### Example 5: Format Conversion with Encoding Checks

```c
#include <mulle-bitmap/mulle-bitmap.h>

struct CGBitmap   ensure_rgba_format( struct CGBitmap src)
{
   struct CGBitmapInfo    rgbaInfo;
   struct CGBitmap        result;
   CGBitmapEncoding       encoding;

   encoding = CGBitmapGetEncoding( src);

   // Already RGBA bytes? Return as-is
   if( CGBitmapEncodingIsRGBABytes( encoding))
      return( src);

   // Convert to RGBA, preserving flip status
   rgbaInfo = CGBitmapInfoMake( CGBitmapGetSize( src),
                                0,
                                CGBitmapEncodingIsFlipped( encoding)
                                   ? CGBitmapEncodingFlipYRGBABytes
                                   : CGBitmapEncodingRGBABytes);

   result = CGBitmapConvert( src, rgbaInfo, &mulle_default_allocator);

   // Clean up source if conversion succeeded
   if( !CGBitmapIsNull( result))
      CGBitmapDone( src);

   return( result);
}
```

## 7. Dependencies

- **mulle-core** - Provides mulle-allocator for memory management, mulle-buffer for utilities, basic C types like NSInteger, and foundational utilities (mulle-c11)
- **stb_image.h** - Sean Barrett's image loading library (embedded)
- **stb_image_resize2.h** - Sean Barrett's image resizing library (embedded)
