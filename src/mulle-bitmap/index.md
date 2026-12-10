# mulle-bitmap Library Documentation for AI
<!-- Keywords: bitmap, integer, pixel, encoding, conversion, PNG, JPEG -->

## 1. Introduction & Purpose

mulle-bitmap is a library for describing and handling bitmaps using integer values. It provides data structures for representing uncompressed bitmaps in memory, along with utilities for format conversion, basic I/O operations, and pixel manipulation. The library is designed to work with integer-based coordinates and dimensions, distinguishing it from floating-point graphics libraries like mulle-geometry. It includes support for various pixel encodings (RGBA, RGB, monochrome, both byte and float-based), image loading via stb_image (PNG, JPEG, etc.), image writing via stb_image_write (PNG, JPEG), resize/format conversion via stb_image_resize2, and a simple BMP file format writer for debugging purposes. mulle-bitmap is part of the mulle-gfx family and depends on mulle-core for memory allocation and basic C utilities.

## 2. Key Concepts & Design Philosophy

- **Integer-Based Coordinates**: All position and size values use `NSInteger` to avoid overflow issues with unsigned types in algorithms (e.g., `w - 2` when `w = 1`).
- **Pixel-Based vs. Byte-Based**: Sizes are measured in pixels, while stride is measured in bytes. This distinction is critical for memory layout calculations.
- **Separation of Concerns**: `struct CGBitmapInfo` describes bitmap metadata (size, stride, encoding) without owning data, while `struct CGBitmap` combines info with actual pixel data and an optional allocator.
- **Encoding Flexibility**: The `CGBitmapEncoding` type is a bitfield that describes pixel format (color space, component count, data type, flip status) allowing the library to handle multiple formats generically.
- **FlipY Coordinate System**: Bitmaps can be stored with Y-axis flipped (common for OpenGL textures vs. traditional image formats).
- **Fallback Conversions**: Format conversion uses stb_image_resize2 internally for geometry changes and is intentionally simple/inefficient for encoding changes — intended as fallback, not production conversion.
- **Static vs. Dynamic**: Bitmaps can reference static memory (allocator=NULL) or own dynamically allocated memory.
- **Allocator Pattern**: Follows mulle-sde pattern of passing explicit allocators for memory management.

## 3. Core API & Data Structures

### 3.1. `CGBitmapTypes.h` — Standalone Geometry & Encoding Types

**Purpose:** This header describes bitmaps without referencing any pixel data. It is deliberately kept free of dependencies beyond mulle-c11 (for `NSInteger`) and the export macro, so it can be included standalone via `#include <mulle-bitmap/CGBitmapTypes.h>` with no linkage required — useful when only the format descriptor or the integer rect math is wanted. Include `CGBitmap.h` for `struct CGBitmap` itself and its operations.

#### `struct CGPixelPoint`
- **Purpose:** Represents a pixel position in 2D space using integer coordinates (pixel position, not byte offset).
- **Key Fields:** 
  - `NSInteger x` — horizontal coordinate
  - `NSInteger y` — vertical coordinate
- **Creation Functions:**
  - `CGPixelPointMake(x, y)` — creates a point
  - `CGPixelPointData(x, y)` — compound literal initializer
  - `CGPixelPointZero` — predefined zero point
- **Operations:**
  - `CGPixelPointEqualToPixelPoint(a, b)` — equality comparison

#### `struct CGPixelSize`
- **Purpose:** Represents bitmap dimensions in pixels.
- **Key Fields:**
  - `NSInteger width` — horizontal size (must be >= 0)
  - `NSInteger height` — vertical size (must be >= 0)
- **Creation Functions:**
  - `CGPixelSizeMake(w, h)` — creates a size with assertions
  - `CGPixelSizeData(w, h)` — compound literal initializer
  - `CGPixelSizeZero` — predefined zero size
- **Operations:**
  - `CGPixelSizeEqualToPixelSize(a, b)` — equality comparison

#### `struct CGPixelRect`
- **Purpose:** Represents a rectangular region in pixel space.
- **Key Fields:**
  - `struct CGPixelPoint origin` — top-left corner
  - `struct CGPixelSize size` — dimensions
- **Creation Functions:**
  - `CGPixelRectMake(x, y, w, h)` — creates a rectangle
  - `CGPixelRectData(x, y, w, h)` — compound literal initializer
  - `CGPixelRectZero` — predefined zero rectangle
  - `CGPixelRectNull` — predefined null/invalid rectangle (origin at NSIntegerMin)
- **Operations:**
  - `CGPixelRectIntersection(r1, r2)` — computes intersection
  - `CGPixelRectUnion(r1, r2)` — computes bounding union

#### `CGBitmapEncoding` (typedef of `uintptr_t`)
- **Purpose:** Encodes pixel format information in a single integer value using bitfields.
- **Bitfield Layout:**
  ```
  | pppppp | xaccffffobbbtnnn | ssssssss |
  | bits   | meaning          | bytes    |
  ```
  - `p`: palette size (bits 24-29)
  - `x`: unused (bit 23)
  - `a`: premultiplied alpha (bit 22) — 0=straight, 1=premultiplied
  - `c`: channel order (bits 20-21) — 0=RGBA, 1=BGRA, 2=ARGB, 3=ABGR
  - `f`: color space/format (bits 16-19) — 0=RGB, 1=HSV
  - `o`: flip flag (bit 15) — 0=normal, 1=Y-flipped
  - `b`: component size (bits 12-14) — 0=char/float, 1=int16/double, 2=int32, 3=int64
  - `t`: type flag (bit 11) — 0=integer, 1=floating-point
  - `n`: color component count (bits 8-10) — 1=mono, 3=RGB, 4=RGBA, 0=palette
  - `s`: pixel size in bytes (bits 0-7)
- **Common Encodings (enum values):**
  - `CGBitmapEncodingRGBABytes` — RGBA, 4 bytes per pixel (main format)
  - `CGBitmapEncodingFlipYRGBABytes` — RGBA flipped Y-axis
  - `CGBitmapEncodingRGBAFloats` — RGBA, 4 floats per pixel
  - `CGBitmapEncodingFlipYRGBAFloats` — RGBA floats flipped
  - `CGBitmapEncodingRGBBytes` — RGB, 3 bytes per pixel
  - `CGBitmapEncodingFlipYRGBBytes` — RGB flipped
  - `CGBitmapEncodingRGBFloats` — RGB, 3 floats per pixel
  - `CGBitmapEncodingFlipYRGBFloats` — RGB floats flipped
  - `CGBitmapEncodingMonochromeBytes` — grayscale, 1 byte per pixel
  - `CGBitmapEncodingFlipYMonochromeBytes` — grayscale flipped
  - `CGBitmapEncodingMonochromeFloats` — grayscale, 1 float per pixel
  - `CGBitmapEncodingFlipYMonochromeFloats` — grayscale floats flipped
  - `CGBitmapEncodingBGRABytes` / `CGBitmapEncodingARGBBytes` / `CGBitmapEncodingABGRBytes` — alternate channel orders
  - `CGBitmapEncodingRGBAPremultipliedBytes` and BGRA/ARGB/ABGR premultiplied variants
  - `CGBitmapEncodingNativeARGB32` — Cairo-native ARGB32 bytes (BGRA on little-endian, ARGB on big-endian), premultiplied
  - `CGBitmapEncodingUnknown` — invalid/unknown encoding (value 0)
- **Query Functions:**
  - `CGBitmapEncodingGetNumberOfColorComponents(e)` — returns 0-4 (0 for palette)
  - `CGBitmapEncodingGetSizeOfComponent(e)` — returns sizeof(char), sizeof(float), etc.
  - `CGBitmapEncodingGetPixelSize(e)` — total bytes per pixel (with assert validating consistency)
  - `CGBitmapEncodingHasAlpha(e)` — true if 4 components
  - `CGBitmapEncodingHasPalette(e)` — true if 0 components
  - `CGBitmapEncodingGetPaletteSize(e)` — palette entry count (asserts HasPalette)
  - `CGBitmapEncodingIsFlipped(e)` — true if Y-flipped
  - `CGBitmapEncodingIsFP(e)` — true if floating-point
  - `CGBitmapEncodingGetColorSpace(e)` — 0=RGB, 1=HSV, etc.
  - `CGBitmapEncodingGetChannelOrder(e)` — 0=RGBA, 1=BGRA, 2=ARGB, 3=ABGR
  - `CGBitmapEncodingIsPremultipliedAlpha(e)` — true if alpha is premultiplied
- **Convenience Predicates:**
  - `CGBitmapEncodingIsRGBABytes(e)` — canonical straight-alpha RGBA bytes, normal or flipped
  - `CGBitmapEncodingIsRGBAFloats(e)` — canonical straight-alpha RGBA floats, normal or flipped
  - `CGBitmapEncodingIsRGBA(e)` — any canonical RGBA format
  - `CGBitmapEncodingIsRGBAOrder(e)` — RGBA channel order regardless of alpha mode
  - `CGBitmapEncodingIsMonochromeBytes(e)` — includes both normal and flipped
  - `CGBitmapEncodingIsMonochromeFloats(e)` — includes both normal and flipped
  - `CGBitmapEncodingIsMonochrome(e)` — any monochrome format
- **Manipulation Functions:**
  - `CGBitmapEncodingByFlipping(e)` — toggles flip bit
  - `CGBitmapEncodingByRemovingFlipping(e)` — clears flip bit
  - `CGBitmapEncodingWithChannelOrder(e, order)` — replaces channel order
  - `CGBitmapEncodingWithPremultipliedAlpha(e)` — sets premultiplied alpha
  - `CGBitmapEncodingByRemovingPremultipliedAlpha(e)` — clears premultiplied alpha
  - `CGBitmapEncodingCompareColorQuality(a, b)` — returns -1/0/1 based on color depth
- **String Conversion:**
  - `CGBitmapEncodingUTF8String(encoding)` — returns human-readable string
- **Low-Level Construction Macros (rarely used directly):**
  - `CGBitmapEncodingMakeHi(f, o, b, t, n)` — assemble high bits
  - `CGBitmapEncodingGetHi(e)` — extract high bits
  - `CGBitmapEncodingGetLo(e)` — extract low bits (byte size)
  - `CGBitmapEncodingMakeWithHiLo(hi, lo)` — combine hi/lo into encoding
  - `CGBitmapEncodingMake(f, o, b, t, n, s)` — full encoding from components

#### `struct CGBitmapInfo`
- **Purpose:** Describes bitmap properties without owning pixel data.
- **Key Fields:**
  - `struct CGPixelSize size` — dimensions in pixels
  - `NSInteger stride` — bytes per scanline (may be negative for bottom-up bitmaps)
  - `CGBitmapEncoding encoding` — pixel format
  ```
             |......... size.width ........|
      -      .-----------------------------.-------.
      :      |                             |       |
  size.height |                             |       |
      :      |                             |       |
      -      '-----------------------------'-------'
             |............... stride ..............|
  ```
  (size is in pixels, stride in bytes)
- **Lifecycle Functions:**
  - `CGBitmapInfoMake(size, stride, encoding)` — creates info, auto-calculates stride if 0, returns CGBitmapInfoNull on invalid params
  - `CGBitmapInfoMakeWH(w, h, stride, encoding)` — convenience with explicit width/height
  - `CGBitmapInfoMakeWHRGBABytes(w, h)` — shortcut for common RGBA format
  - `CGBitmapInfoData(width, height, stride, encoding)` — compound literal initializer
  - `CGBitmapInfoNull` — predefined null/invalid info
- **Query Functions:**
  - `CGBitmapInfoGetSize(info)` — returns size struct
  - `CGBitmapInfoGetStride(info)` — returns stride in bytes
  - `CGBitmapInfoGetEncoding(info)` — returns encoding
  - `CGBitmapInfoGetAllocationLength(info)` — returns total bytes needed (`abs(stride * height)`)
  - `CGBitmapInfoGetLineLength(info)` — returns bytes per line without padding
  - `CGBitmapInfoGetLineByteOffset(info, y)` — computes byte offset for scanline y
  - `CGBitmapInfoGetByteOffset(info, point)` — computes byte offset for pixel at point (with bounds assertions)
- **Comparison:**
  - `CGBitmapInfoEqualToBitmapInfo(a, b)` — bitwise equality via memcmp
- **Pointer Arithmetic:**
  - `CGBitmapInfoGetLineBytes(info, y, bytes)` — returns pointer to scanline y
  - `CGBitmapInfoGetPixelBytes(info, origin, bytes)` — returns pointer to pixel at origin
  - `CGBitmapInfoGetPreviousLineBytes(info, curr)` — moves pointer up one scanline (`curr - stride`)
  - `CGBitmapInfoGetNextLineBytes(info, curr)` — moves pointer down one scanline (`curr + stride`)

### 3.2. `CGBitmap.h` — Core Bitmap Struct & Operations

**Purpose:** Defines `struct CGBitmap` and the operations on it. Includes `CGBitmapTypes.h` for the geometry and encoding types.

#### `struct CGBitmap`
- **Purpose:** Represents an actual bitmap in memory with ownership semantics.
- **Key Fields:**
  - `void *bytes` — pointer to pixel data (NULL if invalid)
  - `struct CGBitmapInfo info` — bitmap metadata
  - `struct mulle_allocator *allocator` — memory allocator (NULL means static)
- **Lifecycle Functions:**
  - `CGBitmapMake(bytes, info, allocator)` — creates bitmap referencing existing memory; returns CGBitmapNull if bytes is NULL
  - `CGBitmapInit(p, bytes, info, allocator)` — initializes existing struct via pointer
  - `CGBitmapDone(bitmap)` — frees bytes if allocator is non-NULL (value semantics)
  - `_CGBitmapDone(p)` — frees bytes if allocator is non-NULL (pointer semantics)
  - `CGBitmapData(bytes, info, allocator)` — compound literal initializer
  - `CGBitmapNull` — predefined null/invalid bitmap
  - `CGBitmapStaticRGBABytesData(bytes, w, h)` — compound literal for a static RGBA byte bitmap
  - `CGBitmapStaticRGBAFloatsData(floats, w, h)` — compound literal for a static RGBA float bitmap
- **Validation:**
  - `CGBitmapIsNull(bitmap)` — checks if bytes pointer is NULL
- **Query Functions:**
  - `CGBitmapGetSize(bitmap)` / `_CGBitmapGetSize(p)` — returns pixel dimensions
  - `CGBitmapGetWidth(bitmap)` — returns width
  - `CGBitmapGetHeight(bitmap)` — returns height
  - `CGBitmapGetStride(bitmap)` — returns stride in bytes
  - `CGBitmapGetEncoding(bitmap)` / `_CGBitmapGetEncoding(p)` — returns encoding
  - `CGBitmapGetBitmapInfo(bitmap)` — returns info struct
  - `CGBitmapGetAllocator(bitmap)` — returns allocator pointer
  - `CGBitmapGetBytes(bitmap)` — returns raw pixel data pointer
  - `CGBitmapGetLineLength(bitmap)` / `_CGBitmapGetLineLength(p)` — returns bytes per line without padding
  - `CGBitmapGetAllocationLength(bitmap)` — returns total bytes
- **Pointer Access:**
  - `CGBitmapGetLineBytes(bitmap, y)` / `_CGBitmapGetLineBytes(p, y)` — returns pointer to scanline y
  - `CGBitmapGetPixelBytes(bitmap, point)` / `_CGBitmapGetPixelBytes(p, point)` — returns pointer to pixel at point
- **Type Predicates:**
  - `CGBitmapHasRGBABytesEncoding(bitmap)` / `_CGBitmapHasRGBABytesEncoding(p)`
  - `CGBitmapHasMonochromeByteEncoding(bitmap)` / `_CGBitmapHasMonochromeByteEncoding(p)`
- **Conversion:**
  - `CGBitmapNeedsConversion(bitmap, info)` — checks if conversion is needed (all three fields differ)
  - `CGBitmapConvert(image, dstInfo, allocator)` — converts bitmap to new format/size, always allocates; returns CGBitmapNull on failure
  - `CGBitmapCopy(image, allocator)` — duplicates bitmap with same format via CGBitmapConvert
- **Pixel Operations:**
  - `_CGBitmapGetPixelRGBAFloatComponents(bitmap, point, rgba[4])` — reads a single pixel as RGBA floats (0-1 range); returns 1 on success, 0 on out-of-bounds
  - `CGBitmapColorAverage1x1AtPoint(bitmap, x, y, rgba[4])` — bilinearly samples color at floating-point coordinates with boundary clamping; sets rgba to 0 if bitmap is null

### 3.3. `CGBitmap+BMP.h` — BMP File Format I/O

#### Low-Level BMP Writing Functions
- **Purpose:** Direct BMP file writing for debugging purposes, not production image I/O.
- **Functions:**
  - `int bmp_rgba32_write_file(char *filename, void *image, unsigned int width, unsigned int height, int stridebytes)`
  - `int bmp_grayscale_write_file(char *filename, void *image, unsigned int width, unsigned int height, int stridebytes)`
  - `int bmpfile_write_rgba32_header(FILE *fp, unsigned int width, unsigned int height)`
  - `int bmpfile_write_rgba32_bitmap(FILE *fp, void *bitmap, unsigned int width, unsigned int height, int stridebytes)`
  - `int bmpfile_write_grayscale_bitmap(FILE *fp, void *bitmap, unsigned int width, unsigned int height, int stridebytes)`

#### High-Level CGBitmap BMP Functions
- `int CGBitmapWriteToBMPFile(struct CGBitmap bitmap, char *filename)` — writes CGBitmap to BMP file, handles format conversion
- `int CGBitmapDump(struct CGBitmap bitmap)` — debug utility, writes to auto-numbered file `dump-0000.bmp`

### 3.4. `CGBitmap+STBImage.h` — Image Loading & Writing via STB

#### Image Loading Functions
- **Purpose:** Load images from various formats (PNG, JPEG, BMP, GIF) using stb_image.
- **Functions:**
  - `void CGBitmapInitWithContentsOfFile(struct CGBitmap *bitmap, char* filename)` — loads image from file path
  - `void _CGBitmapInitWithFILE(struct CGBitmap *bitmap, FILE *fp)` — loads image from FILE* stream
  - `void CGBitmapInitWithFileBytes(struct CGBitmap *bitmap, void *bytes, size_t length)` — loads image from memory buffer
- **Notes:** Always requests 4-channel RGBA output. On failure, zeros the bitmap struct. Memory is allocated via `mulle_stb_allocator`; use `_CGBitmapDone()` to free.

#### Image Info Query Functions
- **Purpose:** Query image dimensions, component count and other details without fully decoding, using stb_image's `stbi_info2` API.
- **Type:**
  ```c
  typedef struct
  {
     int type; // STBI_type_*; if this is STBI_type_unsupported (0), the other fields are meaningless

     int x;
     int y;
     int comp;

     int is_16_bit;
     int is_hdr;
     int is_iphone_png;
  } stbi_info_res;
  ```
- **Type enum (`STBI_type_*`):** `STBI_type_unsupported` (0), `STBI_type_jpeg`, `STBI_type_png`, `STBI_type_gif`, `STBI_type_bmp`, `STBI_type_psd`, `STBI_type_pnm`, `STBI_type_hdr`, `STBI_type_tga`.
- **Functions:**
  - `stbi_info_res stbi_info2_from_memory(stbi_uc const *buffer, int len)` — queries info from a memory buffer
  - `stbi_info_res stbi_info2_from_callbacks(stbi_io_callbacks const *clbk, void *user)` — queries info from I/O callbacks
  - `stbi_info_res stbi_info2(char const *filename)` — queries info from a file path (omitted when `STBI_NO_STDIO`)
  - `stbi_info_res stbi_info2_from_file(FILE *f)` — queries info from a `FILE *` (omitted when `STBI_NO_STDIO`)
- **Notes:** Replaces the older out-parameter `stbi_info*` functions (which remain available). Check `type != STBI_type_unsupported` before using the other fields.

#### Image Writing Functions
- **Purpose:** Write RGBA bitmap data to PNG or JPEG files using stb_image_write.
- **Functions:**
  - `int CGBitmapWriteToPNGFile(struct CGBitmap bitmap, char *filename)` — returns 0 on success, -1 on failure
  - `int CGBitmapWriteToJPGFile(struct CGBitmap bitmap, char *filename, int quality)` — quality 1-100; returns 0 on success, -1 on failure
- **Notes:** These accept any supported encoding and canonicalize alternate channel orders, premultiplied alpha, and flipped bitmaps to tightly packed straight-alpha RGBA before writing. Returns -1 with errno=EINVAL if conversion fails. PNG output optionally uses zlib compression if `<zlib.h>` is available at compile time.

#### STB Conversion (Internal)
- `int _CGBitmapConvertSTB(struct CGBitmap dstImage, struct CGBitmap srcImage)` — low-level STB-based pixel format conversion and resize between two pre-allocated CGBitmap structs; used internally by `CGBitmapConvert` for geometry changes. Uses stb_image_resize2 and declines encodings with non-RGBA channel order or premultiplied alpha.

#### Global Allocators
- `struct mulle_allocator mulle_stb_allocator` — allocator used by stb_image for loading (frees via `stbi_image_free`; calloc/reallocarray abort)
- `struct mulle_allocator mulle_stbir_allocator` — allocator used by stb_image_resize2 for resizing (frees via `STBIR_FREE`; calloc/reallocarray abort)

### 3.5. `mulle-bitmap.h` — Umbrella Header
- Includes `CGBitmap.h`, `CGBitmap+STBImage.h`, `CGBitmap+BMP.h`, plus `stb_image.h`, `stb_image_resize2.h`, `stb_image_write.h`.
- Defines `MULLE__BITMAP_VERSION` as `((0UL << 20) | (2 << 8) | 0)` (0.2.0).

### 3.6. Configuration Options
- `MULLE_BITMAP_NO_STB_IMAGE_IMPLEMENTATION` — skip embedding stb_image implementation
- `MULLE_BITMAP_NO_STB_IMAGE_WRITE_IMPLEMENTATION` — skip embedding stb_image_write implementation
- `MULLE_BITMAP_NO_STB_IMAGE_RESIZE_IMPLEMENTATION` — skip embedding stb_image_resize2 implementation
- `MULLE_BITMAP_NO_STB_IMAGE_RESIZE` — disable STB-based conversion, fall back to naive nearest-neighbor resampling
- `STB_IMAGE_STATIC` — declare all stb_image functions with static linkage (avoids leaking them into the global namespace)
- `STBI_NO_LINEAR` — remove the `stbi_loadf` family of float-returning functions
- `STBI_MINGW_ENABLE_SSE2` — allow SSE2 on 32-bit MinGW (disabled by default due to compiler ABI caveats)

## 4. Performance Characteristics

- **CGBitmapEncoding Operations:** O(1) bitfield manipulation, inline functions with minimal branching.
- **Bitmap Info Calculations:** O(1) pointer arithmetic for offset calculations, no memory allocation.
- **CGBitmapConvert:** O(width × height). For same-size no-change: O(1) memcpy. For stride-only change: O(height) memcpy per scanline. For encoding-only change (same size): O(width × height) per-pixel read-then-write. For geometry changes: uses stb_image_resize2 when both encodings are RGBA-order with straight alpha, otherwise falls back to nearest-neighbor sampling. Always allocates new bitmap.
- **CGBitmapColorAverage1x1AtPoint:** O(1) bilinear interpolation with boundary clamping (reads up to 4 neighboring pixels).
- **BMP Writing:** O(width × height) scanline-by-scanline write, no buffering optimization.
- **PNG/JPEG Writing:** Via stb_image_write; PNG uses zlib deflate (or custom `STBIW_ZLIB_COMPRESS` via zlib), JPEG uses DCT-based compression.
- **Image Loading:** Depends on stb_image performance, typically O(width × height × decompression complexity).
- **Thread Safety:** Not thread-safe. Bitmaps are mutable structures. External synchronization required for concurrent access. The allocators themselves may have thread-safety properties depending on mulle-allocator implementation.

## 5. AI Usage Recommendations & Patterns

### Best Practices
- **Always check for null:** After conversion or loading operations, verify `!CGBitmapIsNull(bitmap)`.
- **Check conversion needs first:** Use `CGBitmapNeedsConversion()` before calling `CGBitmapConvert()` to avoid unnecessary allocation.
- **Match allocators:** Use the same allocator for `CGBitmapConvert` that you'll use with `CGBitmapDone`.
- **Distinguish static vs. dynamic:** Pass NULL allocator for stack-allocated or external memory, non-NULL for owned memory.
- **Prefer value semantics:** Use `CGBitmapDone(bitmap)` (value) over `_CGBitmapDone(&bitmap)` (pointer) for consistency.
- **Use compound literals:** For temporary structs, prefer `CGPixelPointMake()`, `CGBitmapInfoData()`, etc.
- **Stride handling:** Always use the stride value; do not assume `stride == width * pixelsize` (padding may exist).
- **FlipY awareness:** Check if encoding has flip bit when interfacing with graphics APIs (OpenGL uses flipped, most image formats don't).

### Common Pitfalls
- **Forgetting to call CGBitmapDone:** Memory leak if allocator is non-NULL.
- **Using freed memory:** `CGBitmapConvert` always allocates; don't reuse input bitmap's bytes pointer.
- **Ignoring stride vs. line length:** Stride includes padding, `CGBitmapInfoGetLineLength` doesn't.
- **Mixing value/pointer APIs:** The `_` prefixed functions take pointers, unprefixed take values.
- **Negative dimensions:** All size values must be >= 0, checked by assertions in debug builds.
- **Out-of-bounds access:** Pixel access functions assert bounds in debug but may crash in release.
- **Encoding mismatch:** Don't assume encoding without checking; use predicate functions.
- **BMP for debugging only:** The BMP writer is not optimized and has limited format support.
- **PNG/JPEG canonicalization:** `CGBitmapWriteToPNGFile` and `CGBitmapWriteToJPGFile` convert alternate layouts to straight-alpha RGBA automatically; do not pre-convert unless you want to inspect the converted bitmap.
- **Premultiplied alpha:** Straight and premultiplied RGBA are distinct encodings. Use the explicit `...PremultipliedBytes` variants; converting to/from them unpremultiplies/premultiplies per pixel.

### Idiomatic Usage
- **Initialize static bitmaps:** Use `CGBitmapStaticRGBABytesData()` for stack arrays of RGBA bytes, or `CGBitmapStaticRGBAFloatsData()` for float arrays.
- **Auto-calculate stride:** Pass 0 for stride in `CGBitmapInfoMake()` to use default (`width * pixelSize`).
- **Conversion pattern:**
  ```c
  if( CGBitmapNeedsConversion( src, dstInfo))
      dst = CGBitmapConvert( src, dstInfo, allocator);
  else
      dst = src;
  ```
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

   CGBitmapDump( bitmap);  // writes to dump-0000.bmp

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

   if( ! CGBitmapIsNull( convertedBitmap))
   {
      CGBitmapWriteToBMPFile( convertedBitmap, "output.bmp");
      CGBitmapDone( convertedBitmap);
   }

   CGBitmapDone( loadedBitmap);
   return( 0);
}
```

### Example 3: Pixel-Level Access and Bilinear Sampling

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
   if( ! CGBitmapIsNull( result))
      CGBitmapDone( src);

   return( result);
}
```

### Example 6: Loading Image and Writing as PNG/JPEG

```c
#include <mulle-bitmap/mulle-bitmap.h>

int   main( void)
{
   struct CGBitmap   bitmap;

   // Load from file (any format stb_image supports)
   CGBitmapInitWithContentsOfFile( &bitmap, "input.png");
   if( CGBitmapIsNull( bitmap))
      return( 1);

   // Write as PNG - returns 0 on success
   if( CGBitmapWriteToPNGFile( bitmap, "output.png"))
      mulle_printf( "PNG write failed\n");

   // Write as JPEG with quality 90
   if( CGBitmapWriteToJPGFile( bitmap, "output.jpg", 90))
      mulle_printf( "JPEG write failed\n");

   CGBitmapDone( bitmap);
   return( 0);
}
```

### Example 7: Re-encoding Between Formats (Same Size)

```c
#include <mulle-bitmap/mulle-bitmap.h>

static unsigned char   rgba_pixels[ 2][ 2][ 4] =
{
   { { 0x61, 0x31, 0x01, 0xF1 }, { 0x02, 0x32, 0x62, 0xF1 } },
   { { 0x82, 0x92, 0xA2, 0xF2 }, { 0xA3, 0x93, 0x83, 0xF3 } }
};

int   main( void)
{
   struct CGBitmap        srcImage;
   struct CGBitmap        dstImage;
   struct CGBitmapInfo    dstInfo;

   srcImage = CGBitmapMake( rgba_pixels,
                            CGBitmapInfoMakeWHRGBABytes( 2, 2),
                            NULL);

   dstInfo  = CGBitmapInfoMake( CGPixelSizeMake( 2, 2),
                                0,
                                CGBitmapEncodingMonochromeBytes);

   dstImage = CGBitmapConvert( srcImage, dstInfo, NULL);

   CGBitmapDone( dstImage);
   return( 0);
}
```

## 7. Dependencies

- **mulle-core** — Provides mulle-allocator for memory management, basic C types like NSInteger, and foundational utilities (mulle-c11)
- **zlib** — Optional dependency for improved PNG compression via `STBIW_ZLIB_COMPRESS`; automatically used if `<zlib.h>` is available at compile time
- **stb_image.h** — Sean Barrett's image loading library (embedded)
- **stb_image_resize2.h** — Sean Barrett's image resizing library (embedded)
- **stb_image_write.h** — Sean Barrett's image writing library (embedded, used for PNG/JPEG output)
