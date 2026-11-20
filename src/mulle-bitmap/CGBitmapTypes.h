//
//  CGBitmap.h
//  mulle-bitmap
//
//  Copyright (c) 2021 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
#ifndef cg_bitmap_types_h__
#define cg_bitmap_types_h__

//
// Geometry and pixel format description types. This header describes bitmaps
// without referencing any pixel data, so it is deliberately kept free of
// dependencies beyond mulle-c11 (for NSInteger) and the export macro.
// Include CGBitmap.h for `struct CGBitmap` itself and the operations on it.
//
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
MULLE__BITMAP_GLOBAL
struct CGPixelRect   CGPixelRectIntersection( struct CGPixelRect r1,
                                             struct CGPixelRect r2);

MULLE__BITMAP_GLOBAL
struct CGPixelRect   CGPixelRectUnion( struct CGPixelRect r1,
                                      struct CGPixelRect r2);


// MulleCG can only draw CGBitmapEncodingRGBABytes and
// CGBitmapEncodingFlipYRGBABytes. But occasionally it needs to handle other
// formats as well.
//
// | pppppp | xaccffffobbbtnnn | ssssssss |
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
// c: channel order 0:RGBA 1:BGRA 2:ARGB 3:ABGR
// a: 0 straight alpha, 1 premultiplied alpha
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


enum CGBitmapEncodingChannelOrder
{
   CGBitmapEncodingChannelOrderRGBA = 0,
   CGBitmapEncodingChannelOrderBGRA = 1,
   CGBitmapEncodingChannelOrderARGB = 2,
   CGBitmapEncodingChannelOrderABGR = 3
};


#define CGBitmapEncodingChannelOrderShift   20
#define CGBitmapEncodingChannelOrderMask    ((CGBitmapEncoding) 0x3 << CGBitmapEncodingChannelOrderShift)
#define CGBitmapEncodingPremultipliedAlpha  ((CGBitmapEncoding) 0x1 << 22)

//
// Byte-order variants. These are byte-order names, not CPU endianness:
// BGRA is the byte layout of little-endian ARGB32, ARGB is the byte layout
// of big-endian ARGB32.
//
#define CGBitmapEncodingBGRABytes \
   (CGBitmapEncodingRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderBGRA << CGBitmapEncodingChannelOrderShift))
#define CGBitmapEncodingFlipYBGRABytes \
   (CGBitmapEncodingFlipYRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderBGRA << CGBitmapEncodingChannelOrderShift))
#define CGBitmapEncodingARGBBytes \
   (CGBitmapEncodingRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderARGB << CGBitmapEncodingChannelOrderShift))
#define CGBitmapEncodingFlipYARGBBytes \
   (CGBitmapEncodingFlipYRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderARGB << CGBitmapEncodingChannelOrderShift))
#define CGBitmapEncodingABGRBytes \
   (CGBitmapEncodingRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderABGR << CGBitmapEncodingChannelOrderShift))
#define CGBitmapEncodingFlipYABGRBytes \
   (CGBitmapEncodingFlipYRGBABytes | ((CGBitmapEncoding) CGBitmapEncodingChannelOrderABGR << CGBitmapEncodingChannelOrderShift))

#define CGBitmapEncodingRGBAPremultipliedBytes \
   (CGBitmapEncodingRGBABytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingFlipYRGBAPremultipliedBytes \
   (CGBitmapEncodingFlipYRGBABytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingBGRAPremultipliedBytes \
   (CGBitmapEncodingBGRABytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingFlipYBGRAPremultipliedBytes \
   (CGBitmapEncodingFlipYBGRABytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingARGBPremultipliedBytes \
   (CGBitmapEncodingARGBBytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingFlipYARGBPremultipliedBytes \
   (CGBitmapEncodingFlipYARGBBytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingABGRPremultipliedBytes \
   (CGBitmapEncodingABGRBytes | CGBitmapEncodingPremultipliedAlpha)
#define CGBitmapEncodingFlipYABGRPremultipliedBytes \
   (CGBitmapEncodingFlipYABGRBytes | CGBitmapEncodingPremultipliedAlpha)

//
// The native memory layout of a Cairo ARGB32 image surface. Cairo's format is
// logically ARGB32 with premultiplied alpha, but the bytes are B,G,R,A on
// little-endian CPUs and A,R,G,B on big-endian CPUs.
//
#if defined( __BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
# define CGBitmapEncodingNativeARGB32   CGBitmapEncodingARGBPremultipliedBytes
#else
# define CGBitmapEncodingNativeARGB32   CGBitmapEncodingBGRAPremultipliedBytes
#endif


static inline int  CGBitmapEncodingGetNumberOfColorComponents( CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetHi( e) & 0x7);
}


static inline size_t  CGBitmapEncodingGetSizeOfComponent( CGBitmapEncoding e)
{
   //
   // the switch value is the `t` bit (0 integer, 1 fp) plus the `b`
   // component size selector shifted up by one
   //
   switch( (CGBitmapEncodingGetHi( e) >> 3) & 0xF)
   {
        // integer
   case 0x0 + (0x00 << 1) : return( sizeof( char));
   case 0x0 + (0x01 << 1) : return( sizeof( int16_t));
   case 0x0 + (0x02 << 1) : return( sizeof( int32_t));
   case 0x0 + (0x03 << 1) : return( sizeof( int64_t));

        // fp
   case 0x1 + (0x00 << 1) : return( sizeof( float));
   case 0x1 + (0x01 << 1) : return( sizeof( double));

        // b >= 4 is undefined for both, as is fp with b == 2 or 3
   default                : assert( 0 && "unknown component size");
                            return( 0);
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
   //
   // MEMO: this assert fires for palette encodings, which have n == 0 and
   //       therefore compute a pixel size of 0. That's intentional for now:
   //       CGBitmapEncodingPaletteMake is "abandoned really" and nothing
   //       constructs one, so let the assert be the marker that palette
   //       support is unfinished rather than hide it behind a special case.
   //
   assert( (CGBitmapEncodingGetNumberOfColorComponents( e) *
            CGBitmapEncodingGetSizeOfComponent( e)) == CGBitmapEncodingGetLo( e));
   return( CGBitmapEncodingGetLo( e));
}


static inline int  CGBitmapEncodingIsFlipped( CGBitmapEncoding e)
{
   return( (CGBitmapEncodingGetHi( e) >> 7) & 0x1);
}


static inline CGBitmapEncoding  CGBitmapEncodingByFlipping( CGBitmapEncoding e)
{
   NSInteger   hi;
   NSInteger   lo;

   hi = CGBitmapEncodingGetHi( e);
   lo = CGBitmapEncodingGetLo( e);
   return( CGBitmapEncodingMakeWithHiLo( hi ^ 0x80, lo));
}


static inline CGBitmapEncoding  CGBitmapEncodingByRemovingFlipping( CGBitmapEncoding e)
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


static inline int   CGBitmapEncodingGetChannelOrder( CGBitmapEncoding e)
{
   return( (int) ((e & CGBitmapEncodingChannelOrderMask) >>
                  CGBitmapEncodingChannelOrderShift));
}


static inline CGBitmapEncoding
   CGBitmapEncodingWithChannelOrder( CGBitmapEncoding e,
                                     enum CGBitmapEncodingChannelOrder order)
{
   return( (e & ~CGBitmapEncodingChannelOrderMask) |
           ((CGBitmapEncoding) order << CGBitmapEncodingChannelOrderShift));
}


static inline int   CGBitmapEncodingIsPremultipliedAlpha( CGBitmapEncoding e)
{
   return( (e & CGBitmapEncodingPremultipliedAlpha) != 0);
}


static inline CGBitmapEncoding
   CGBitmapEncodingWithPremultipliedAlpha( CGBitmapEncoding e)
{
   return( e | CGBitmapEncodingPremultipliedAlpha);
}


static inline CGBitmapEncoding
   CGBitmapEncodingByRemovingPremultipliedAlpha( CGBitmapEncoding e)
{
   return( e & ~CGBitmapEncodingPremultipliedAlpha);
}


static inline int  CGBitmapEncodingGetColorSpace( CGBitmapEncoding e)
{
   return( (CGBitmapEncodingGetHi( e) >> 8) & 0xF);
}


static inline int   CGBitmapEncodingIsRGBAOrder( CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetChannelOrder( e) ==
           CGBitmapEncodingChannelOrderRGBA);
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
          - (CGBitmapEncodingGetNumberOfColorComponents( b) * CGBitmapEncodingGetSizeOfComponent( b));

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


#endif
