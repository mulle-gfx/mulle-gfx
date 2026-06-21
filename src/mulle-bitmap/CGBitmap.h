#ifndef cg_bitmap_h__
#define cg_bitmap_h__

#include "include.h"

#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include <string.h>


//
// these definitions are for "framebuffer" bitmaps
// for algorithms its often easier to have point and width as signed
// so for example for a small width (w = 1) something like i <  w - 2
// doesn't suddenly overflow.
//
// Actually CGBitmap is probably more accurately called CGPixelmap, but
// pixelmap or pixmap never really caught on as lingo. We want to stay
// integer based for the most part when dealing with bitmaps, so CGPoint
// isn't really ideal. (MEMO: could rethink this though, javascript does
// everything in floating point AFAIK)
//
// Used to name the integer point `struct CGPixelPoint`, but I never
// liked it. Other considerations:
//
// IntPoint          // lacks prefix
// IntegerPoint      // lacks prefix
// CGIPoint          // too close to CGPoint
// CGIntPoint        // not really an int
// CGIntegerPoint    // longish
// BMPoint           // weird prefix
// IBPoint           // interface builder association
// BitmapPoint       // lacks prefix
// CGBitmapPoint     //
// CGPixelPoint      // personal preference...
// CGGridPoint       //
// PixelPoint        //
// GFXPoint          // hard to use GFX prefix consistently

// This is pixel position, not byte offset
typedef struct CGPixelPoint
{
   NSInteger   x;
   NSInteger   y;
} CGPixelPoint;


#define CGPixelPointData( i_x, i_y) \
(struct CGPixelPoint) {             \
   .x = i_x,                        \
   .y = i_y                         \
}


static inline struct CGPixelPoint    CGPixelPointMake( NSInteger x, NSInteger y)
{
   return( (struct CGPixelPoint){ .x = x, .y = y });
}

#define CGPixelPointZero   CGPixelPointMake( 0, 0)


static inline int   CGPixelPointEqualToPixelPoint( struct CGPixelPoint a,
                                                   struct CGPixelPoint b)
{
    return( a.x == b.x && a.y == b.y);
}


//
// these are pixel values, not bytes. To get to the size of a line
// multiply width with sizeof( pixel)
//
typedef struct CGPixelSize
{
   NSInteger   width;
   NSInteger   height;
} CGPixelSize;

#define CGPixelSizeData( i_w, i_h) \
(struct CGPixelSize) {             \
   .width  = i_w,                  \
   .height = i_h                   \
}


static inline struct CGPixelSize    CGPixelSizeMake( NSInteger w, NSInteger h)
{
   assert( w >= 0);
   assert( h >= 0);

   return( (struct CGPixelSize){ .width = w, .height = h });
}

#define CGPixelSizeZero  CGPixelSizeMake( 0, 0)


static inline int   CGPixelSizeEqualToPixelSize( struct CGPixelSize a,
                                                 struct CGPixelSize b)
{
    return( a.width == b.width && a.height == b.height);
}


typedef struct CGPixelRect
{
   struct CGPixelPoint   origin;
   struct CGPixelSize    size;
} CGPixelRect;


#define CGPixelRectData( i_x, i_y, i_w, i_h) \
(struct CGPixelRect) {                       \
   .origin.x    = i_x,                       \
   .origin.y    = i_y,                       \
   .size.width  = i_w,                       \
   .size.height = i_h                        \
}


static inline struct CGPixelRect    CGPixelRectMake( NSInteger x,
                                                     NSInteger y,
                                                     NSInteger w,
                                                     NSInteger h)
{
   return( (struct CGPixelRect){ .origin.x = x,
                                 .origin.y = y,
                                 .size.width = w,
                                 .size.height = h
                               });
}


#define CGPixelRectZero   CGPixelRectMake( 0, 0, 0, 0)
#define CGPixelRectNull   CGPixelRectMake( NSIntegerMin, NSIntegerMin, 0, 0)


// defined as we go along
struct CGPixelRect   CGPixelRectIntersection( struct CGPixelRect r1,
                                                        struct CGPixelRect r2);

struct CGPixelRect CGPixelRectUnion( struct CGPixelRect r1,
                                               struct CGPixelRect r2);


// MulleCG can only draw CGBitmapEncodingRGBABytes and
// CGBitmapEncodingFlipYRGBABytes. But occasionally it needs to handle other
// formats as well.
//
// | pppppp | xxxxffffobbbtnnn | ssssssss |
// |--------|------------------|----------|
// | 222222 | 2222111111111100 | 00000000 |
// | 987654 | 3210987654321098 | 76543210 |
//
// p: palette size
// s: pixel size in bytes
// n: color count 0-7   // 1: mono 3: e.g rgb  4: e.g. RGBA  0: palette
// t: 0 integer 1: FP
// b: 0: char/float  1:int16_t,double  2:int32_t, 3: int64_t
// o: 0 not flipped, 1 flipped
// f: 0 RGB(A)
// f: 1 HSV
// x: unused

#define CGBitmapEncodingMakeHi( f, o, b, t, n) \
   (((f & 0xF) << 8) | ((o & 0x1) << 7) | ((b & 0x7) << 4) | ((t & 0x1) << 3) | (n & 0x7))

#define CGBitmapEncodingGetHi( e)  ((e) >> 8)
#define CGBitmapEncodingGetLo( e)  ((e) & 0xFF)

#define CGBitmapEncodingMakeWithHiLo( hi, lo) (((hi) << 8) | ((lo) & 0xFF))

#define CGBitmapEncodingMake( f, o, b, t, n, s)  \
   CGBitmapEncodingMakeWithHiLo( CGBitmapEncodingMakeHi( f, o, b, t, n), s)

// abandoned really
#define CGBitmapEncodingPaletteMake( f, s, p)                                \
   (CGBitmapEncodingMakeWithHiLo( CGBitmapEncodingMakeHi( f, 0, 0, 0, 0), s) \
                                  | ((uint32_t) (p) << 24))


enum CGBitmapEncoding
{
   // these two are the only "main" encodings in use
   CGBitmapEncodingRGBABytes             = CGBitmapEncodingMake( 0, 0, 0, 0, 4, 4 * sizeof( uint8_t)),
   CGBitmapEncodingFlipYRGBABytes        = CGBitmapEncodingMake( 0, 1, 0, 0, 4, 4 * sizeof( uint8_t)),
   CGBitmapEncodingRGBAFloats            = CGBitmapEncodingMake( 0, 0, 0, 1, 4, 4 * sizeof( float)),
   CGBitmapEncodingFlipYRGBAFloats       = CGBitmapEncodingMake( 0, 1, 0, 1, 4, 4 * sizeof( float)),

   // used by framebuffer reads
   CGBitmapEncodingMonochromeBytes       = CGBitmapEncodingMake( 0, 0, 0, 0, 1, 1 * sizeof( uint8_t)),
   CGBitmapEncodingFlipYMonochromeBytes  = CGBitmapEncodingMake( 0, 1, 0, 0, 1, 1 * sizeof( uint8_t)),
   CGBitmapEncodingMonochromeFloats      = CGBitmapEncodingMake( 0, 0, 0, 1, 1, 1 * sizeof( float)),
   CGBitmapEncodingFlipYMonochromeFloats = CGBitmapEncodingMake( 0, 1, 0, 1, 1, 1 * sizeof( float)),

   // used by I/O
   CGBitmapEncodingRGBBytes              = CGBitmapEncodingMake( 0, 0, 0, 0, 3, 3 * sizeof( uint8_t)),
   CGBitmapEncodingFlipYRGBBytes         = CGBitmapEncodingMake( 0, 1, 0, 0, 3, 3 * sizeof( uint8_t)),
   CGBitmapEncodingRGBFloats             = CGBitmapEncodingMake( 0, 0, 0, 1, 3, 3 * sizeof( float)),
   CGBitmapEncodingFlipYRGBFloats        = CGBitmapEncodingMake( 0, 1, 0, 1, 3, 3 * sizeof( float)),
};

#define CGBitmapEncodingUnknown 0


typedef uintptr_t   CGBitmapEncoding;


static inline int  CGBitmapEncodingGetNumberOfColorComponents( CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetHi( e) & 0x7);
}


static inline size_t  CGBitmapEncodingGetSizeOfComponent( CGBitmapEncoding e)
{
   switch( (CGBitmapEncodingGetHi( e) >> 3) & 0xF)
   {
        // integer
   case 0x0 + (0x00 << 1) : return( sizeof( char));
   case 0x0 + (0x01 << 1) : return( sizeof( int16_t));
   case 0x0 + (0x02 << 1) : return( sizeof( int32_t));
   case 0x0 + (0x03 << 1) : return( sizeof( int64_t));

        // fp
   case 0x1 + (0x00 << 1) : return( sizeof( float));
   default                : return( sizeof( double));
   }
}


static inline int   CGBitmapEncodingHasAlpha( CGBitmapEncoding e)
{
   // seems true for now
   return( CGBitmapEncodingGetNumberOfColorComponents( e) == 4);
}


static inline int   CGBitmapEncodingHasPalette( CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetNumberOfColorComponents( e) == 0);
}


static inline int   CGBitmapEncodingGetPaletteSize( CGBitmapEncoding e)
{
   assert( CGBitmapEncodingHasPalette( e));
   return( (uint32_t) e >> 24);
}


static inline size_t   CGBitmapEncodingGetPixelSize( CGBitmapEncoding e)
{
   assert( (CGBitmapEncodingGetNumberOfColorComponents( e) *
            CGBitmapEncodingGetSizeOfComponent( e)) == CGBitmapEncodingGetLo( e));
   return( CGBitmapEncodingGetLo( e));
}


static inline int  CGBitmapEncodingIsFlipped( CGBitmapEncoding e)
{
   return( (CGBitmapEncodingGetHi( e) >> 7) & 0x1);
}


static inline int  CGBitmapEncodingByFlipping( CGBitmapEncoding e)
{
   NSInteger   hi;
   NSInteger   lo;

   hi = CGBitmapEncodingGetHi( e);
   lo = CGBitmapEncodingGetLo( e);
   return( CGBitmapEncodingMakeWithHiLo( hi ^ 0x80, lo));
}


static inline int  CGBitmapEncodingByRemovingFlipping( CGBitmapEncoding e)
{
   NSInteger   hi;
   NSInteger   lo;

   hi = CGBitmapEncodingGetHi( e);
   lo = CGBitmapEncodingGetLo( e);
   return( CGBitmapEncodingMakeWithHiLo( hi & ~0x80, lo));
}


static inline int  CGBitmapEncodingIsFP( CGBitmapEncoding e)
{
   return( (CGBitmapEncodingGetHi( e) >> 3) & 0x1);
}


static inline int  CGBitmapEncodingGetColorSpace( CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetHi( e) >> 8);
}


static inline int   CGBitmapEncodingIsRGBABytes( CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingRGBABytes || e == CGBitmapEncodingFlipYRGBABytes);
}


static inline int   CGBitmapEncodingIsRGBAFloats( CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingRGBAFloats || e == CGBitmapEncodingFlipYRGBAFloats);
}


static inline int   CGBitmapEncodingIsRGBA( CGBitmapEncoding e)
{
   return( CGBitmapEncodingIsRGBABytes( e) || CGBitmapEncodingIsRGBAFloats( e));
}


static inline int   CGBitmapEncodingIsMonochromeBytes( CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingMonochromeBytes || e == CGBitmapEncodingFlipYMonochromeBytes);
}


static inline int   CGBitmapEncodingIsMonochromeFloats( CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingMonochromeFloats || e == CGBitmapEncodingFlipYMonochromeFloats);
}


static inline int   CGBitmapEncodingIsMonochrome( CGBitmapEncoding e)
{
   return( CGBitmapEncodingIsMonochromeBytes( e) || CGBitmapEncodingIsMonochromeFloats( e));
}



static inline int   CGBitmapEncodingCompareColorQuality( CGBitmapEncoding a, CGBitmapEncoding b)
{
   int   diff;

   if( a == b)
      return( 0);
   if( CGBitmapEncodingByFlipping( a) == b)
      return( 0);

   diff = (CGBitmapEncodingGetNumberOfColorComponents( a) * CGBitmapEncodingGetSizeOfComponent( a))
          - (CGBitmapEncodingGetNumberOfColorComponents( b) * CGBitmapEncodingGetSizeOfComponent( a));

   return( (diff < 0) ? -1 : (diff ? 1 : 0));
}





// this is a a mulle addition
// it does not record the size of a pixel though like 1/72.0
struct CGBitmapInfo
{
   struct CGPixelSize    size;
   NSInteger             stride;
   CGBitmapEncoding      encoding;
};


//
//             |......... size.width ........|
//     -       .-----------------------------.-------.
//     :       |                             |       |
// size.height |                             |       |
//     :       |                             |       |
//     -       '-----------------------------'-------'
//             |............... stride ..............|
//
// size is in pixels, stride in bytes
//



#define CGBitmapInfoData( i_width, i_height, i_stride, i_encoding) \
(struct CGBitmapInfo) {                                            \
   .size.width  = i_width,                                         \
   .size.height = i_height,                                        \
   .stride      = i_stride,                                        \
   .encoding    = i_encoding                                       \
}



#define CGBitmapInfoNull   \
((struct CGBitmapInfo) {   \
   .size.width  = 0,       \
   .size.height = 0,       \
   .stride      = 0,       \
   .encoding    = 0        \
})


static inline struct CGBitmapInfo
   CGBitmapInfoMake( struct CGPixelSize size,
                     NSInteger stride,
                     CGBitmapEncoding encoding)
{
   if( size.width <= 0 || size.height <= 0 || encoding == CGBitmapEncodingUnknown)
      return( CGBitmapInfoNull);

   return( (struct CGBitmapInfo){ .size = size,
                                  .stride = stride
                                  ? stride
                                  : size.width * CGBitmapEncodingGetPixelSize( encoding),
                                  .encoding = encoding});
}


static inline struct CGBitmapInfo
   CGBitmapInfoMakeWH( NSInteger w,
                       NSInteger h,
                       NSInteger stride,
                       CGBitmapEncoding encoding)
{
   return( CGBitmapInfoMake( CGPixelSizeMake( w, h), stride, encoding));
}

static inline struct CGBitmapInfo
   CGBitmapInfoMakeWHRGBABytes( NSInteger w, NSInteger h)
{
   return( CGBitmapInfoMake( CGPixelSizeMake( w, h), 0, CGBitmapEncodingRGBABytes));
}


static inline int  CGBitmapInfoEqualToBitmapInfo( struct CGBitmapInfo a,  struct CGBitmapInfo b)
{
   return( ! memcmp( &a, &b, sizeof( struct CGBitmapInfo)));
}


static inline struct CGPixelSize   CGBitmapInfoGetSize( struct CGBitmapInfo info)
{
   return( info.size);
}


static inline NSInteger   CGBitmapInfoGetStride( struct CGBitmapInfo info)
{
   return( info.stride);
}


static inline CGBitmapEncoding
  CGBitmapInfoGetEncoding( struct CGBitmapInfo info)
{
   return( info.encoding);
}


MULLE__BITMAP_GLOBAL
char   *CGBitmapEncodingUTF8String( CGBitmapEncoding encoding);

//
// MEMO:
// If the GL version does not support non-power-of-two sizes, this value must
// be 2^n + 2*border for some integer n. All implementations support texture
// images that are at least 64 texels wide
// Non-power-of-two textures are supported if the GL version is 2.0 or greater,
// or if the implementation exports the GL_ARB_texture_non_power_of_two
// extension.
// We don't do anything here though.
static inline NSUInteger   CGBitmapInfoGetAllocationLength( struct CGBitmapInfo info)
{
   NSInteger   size;

   size = info.stride * info.size.height;
   return( size < 0 ? -size : size); // stride may be negative ?
                                     // doesn't that clash with FlipY ?
}

//
// This is always less or equal to stride. Stride could have some padding
// pixels.
//
static inline NSInteger   CGBitmapInfoGetLineLength( struct CGBitmapInfo info)
{
   NSInteger   nPixels;

   nPixels  = info.size.width;
   nPixels *= CGBitmapEncodingGetPixelSize( info.encoding);
   return( nPixels);
}


static inline NSInteger   CGBitmapInfoGetLineByteOffset( struct CGBitmapInfo info,
                                                         NSInteger y)
{
   return( info.stride * y);
}


static inline NSInteger
  CGBitmapInfoGetByteOffset( struct CGBitmapInfo info, struct CGPixelPoint point)
{
   assert( info.size.width > 0);
   assert( info.size.height > 0);
   assert( point.x < info.size.width);
   assert( point.y < info.size.height);

   return( info.stride * point.y + point.x * CGBitmapEncodingGetPixelSize( info.encoding));
}



// There is also an iterator in CGBitmap.c, which may need to be exposed
//
// curr is start of line, not end of line, for sequential stepping
static inline void *
  CGBitmapInfoGetPreviousLineBytes( struct CGBitmapInfo info, void *curr)
{
   return( &((uint8_t *) curr)[ - (NSInteger) info.stride]);
}


// curr is start of line, not end of line, for sequential stepping
static inline void *
  CGBitmapInfoGetNextLineBytes( struct CGBitmapInfo info, void *curr)
{
   return( &((uint8_t *) curr)[ info.stride]);
}


// curr is start of image
static inline void *
  CGBitmapInfoGetLineBytes( struct CGBitmapInfo info, NSInteger y, void *bytes)
{
   return( &((uint8_t *) bytes)[ CGBitmapInfoGetLineByteOffset( info, y)]);
}


// curr is start of image
static inline void *
  CGBitmapInfoGetPixelBytes( struct CGBitmapInfo info, struct CGPixelPoint origin, void *bytes)
{
   return( &((uint8_t *) bytes)[ CGBitmapInfoGetLineByteOffset( info, origin.y) +
                                 origin.x * CGBitmapEncodingGetPixelSize( info.encoding)]);
}


struct CGBitmap
{
   void                     *bytes;
   struct CGBitmapInfo      info;
   struct mulle_allocator   *allocator;  // NULL is static
};


#define CGBitmapData( i_bytes, i_info, i_allocator) \
(struct CGBitmap) {                                 \
   .bytes     = i_bytes,                            \
   .info      = i_info,                             \
   .allocator = i_allocator                         \
}



#define CGBitmapNull              \
((struct CGBitmap) {              \
   .bytes     = 0,                \
   .info      = CGBitmapInfoNull, \
   .allocator = 0                 \
})


#define CGBitmapStaticRGBABytesData( i_bytes, w, h) \
(struct CGBitmap) {                                 \
   .bytes     = (i_bytes),                          \
   .info      =                                     \
   {                                                \
      .size   = { (w), (h) },                       \
      .stride = (w) * 4,                            \
      .encoding = CGBitmapEncodingRGBABytes         \
   }                                                \
}

#define CGBitmapEncodingRGBAFloats( i_floats, w, h) \
(struct CGBitmap) {                                 \
   .bytes     = (i_floats),                         \
   .info      =                                     \
   {                                                \
      .size   = { (w), (h) },                       \
      .stride = (w) * 4 * sizeof( float),           \
      .encoding = CGBitmapEncodingRGBAFloats        \
   }                                                \
}


static inline struct CGBitmap   CGBitmapMake( void *bytes,
                                              struct CGBitmapInfo info,
                                              struct mulle_allocator *allocator)
{ 
   if( ! bytes)
      return( CGBitmapNull);

   assert( info.size.width >= 0);
   assert( info.size.height >= 0);

   return( (struct CGBitmap) { 
      .bytes     = bytes,
      .info      = info,
      .allocator = allocator
   });
}


static inline int   CGBitmapIsNull( struct CGBitmap bitmap)
{
   return( bitmap.bytes == NULL);
}


static inline void   CGBitmapInit( struct CGBitmap *p,
                                   void *bytes,
                                   struct CGBitmapInfo info,
                                   struct mulle_allocator *allocator)
{
   if( ! p)
      return;

   assert( info.size.width >= 0);
   assert( info.size.height >= 0);

   p->bytes     = bytes;
   p->info      = info;
   p->allocator = allocator; // if NULL no free
}


static inline void   _CGBitmapDone( struct CGBitmap *p)
{
   if( p && p->allocator)
      mulle_allocator_free( p->allocator, p->bytes);
}

static inline void   CGBitmapDone( struct CGBitmap bitmap)
{
   if( bitmap.allocator)
      mulle_allocator_free( bitmap.allocator, bitmap.bytes);
}


static inline int   _CGBitmapHasRGBABytesEncoding( struct CGBitmap *p)
{
   return( CGBitmapEncodingIsRGBABytes( p->info.encoding));
}


static inline int   CGBitmapHasRGBABytesEncoding( struct CGBitmap bitmap)
{
   return( CGBitmapEncodingIsRGBABytes( bitmap.info.encoding));
}



static inline int   _CGBitmapHasMonochromeByteEncoding( struct CGBitmap *p)
{
   return( CGBitmapEncodingIsMonochromeBytes( p->info.encoding));
}


static inline int   CGBitmapHasMonochromeByteEncoding( struct CGBitmap bitmap)
{
   return( CGBitmapEncodingIsMonochromeBytes( bitmap.info.encoding));
}


static inline struct CGPixelSize   _CGBitmapGetSize( struct CGBitmap *p)
{
   return( p->info.size);
}


static inline struct CGPixelSize   CGBitmapGetSize( struct CGBitmap bitmap)
{
   return( bitmap.info.size);
}



static inline void *
  _CGBitmapGetLineBytes( struct CGBitmap *p, NSUInteger y)
{
   return( CGBitmapInfoGetLineBytes( p->info, y, p->bytes));
}


static inline void *
  CGBitmapGetLineBytes( struct CGBitmap bitmap, NSUInteger y)
{
   return( CGBitmapInfoGetLineBytes( bitmap.info, y, bitmap.bytes));
}


static inline NSInteger   _CGBitmapGetLineLength( struct CGBitmap *p)
{
   return( CGBitmapInfoGetLineLength( p->info));
}


static inline NSInteger   CGBitmapGetLineLength( struct CGBitmap bitmap)
{
   return( CGBitmapInfoGetLineLength( bitmap.info));
}



static inline size_t   CGBitmapGetAllocationLength( struct CGBitmap bitmap)
{
   return( CGBitmapInfoGetAllocationLength( bitmap.info));
}




// random access lookup
static inline void *
  _CGBitmapGetPixelBytes( struct CGBitmap *p, struct CGPixelPoint point)
{

   return( CGBitmapInfoGetPixelBytes( p->info, point, p->bytes));
}

static inline void *
  CGBitmapGetPixelBytes( struct CGBitmap bitmap, struct CGPixelPoint point)
{

   return( CGBitmapInfoGetPixelBytes( bitmap.info, point, bitmap.bytes));
}


static inline CGBitmapEncoding   _CGBitmapGetEncoding( struct CGBitmap *p)
{
   return( CGBitmapInfoGetEncoding( p->info));
}


static inline CGBitmapEncoding   CGBitmapGetEncoding( struct CGBitmap bitmap)
{
   return( CGBitmapInfoGetEncoding( bitmap.info));
}


static inline struct CGBitmapInfo   CGBitmapGetBitmapInfo( struct CGBitmap bitmap)
{
   return( bitmap.info);
}


static inline struct mulle_allocator  *CGBitmapGetAllocator( struct CGBitmap bitmap)
{
   return( bitmap.allocator);
}


static inline void   *CGBitmapGetBytes( struct CGBitmap bitmap)
{
   return( bitmap.bytes);
}


static inline NSInteger  CGBitmapGetWidth( struct CGBitmap bitmap)
{
   return( bitmap.info.size.width);
}


static inline NSInteger  CGBitmapGetHeight( struct CGBitmap bitmap)
{
   return( bitmap.info.size.height);
}


static inline NSInteger  CGBitmapGetStride( struct CGBitmap bitmap)
{
   return( CGBitmapInfoGetStride( bitmap.info));
}


static inline int
   CGBitmapNeedsConversion( struct CGBitmap bitmap, struct CGBitmapInfo info)
{
   return( ! CGBitmapInfoEqualToBitmapInfo( bitmap.info, info));
}



//
// This is a generic conversion routine for bitmaps of different
// sized and encodings. it uses stb_image_resize2 for its purposes
//
// return values:
// CGBitmapNull  : image can not be converted
// Otherwise the returned image will always have freshly allocated bytes(!)
// So better ask if CGBitmapNeedsConversion before calling CGBitmapConvert.
//
MULLE__BITMAP_GLOBAL
struct CGBitmap    CGBitmapConvert( struct CGBitmap image,
                                    struct CGBitmapInfo dstInfo,
                                    struct mulle_allocator *allocator);


static inline struct CGBitmap   CGBitmapCopy( struct CGBitmap image,
                                              struct mulle_allocator *allocator)
{
   struct CGBitmap  dstImage;

   dstImage = CGBitmapConvert( image, image.info, allocator);
   return( dstImage);   
}


int  _CGBitmapGetPixelRGBAFloatComponents( struct CGBitmap *bitmap,
                                           struct CGPixelPoint point,
                                           float rgba[ 4]);

MULLE__BITMAP_GLOBAL
void   CGBitmapColorAverage1x1AtPoint( struct CGBitmap bitmap, float x, float y, float rgba[ 4]);


#endif
