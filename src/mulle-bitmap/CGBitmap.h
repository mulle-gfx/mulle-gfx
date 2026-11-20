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
#ifndef cg_bitmap_h__
#define cg_bitmap_h__

//
// `struct CGBitmap` and the operations on it. The geometry and pixel format
// description types live in CGBitmapTypes.h, which can be used on its own if
// only the format descriptor or the integer rect math is wanted.
//
#include "CGBitmapTypes.h"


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

#define CGBitmapStaticRGBAFloatsData( i_floats, w, h) \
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


MULLE__BITMAP_GLOBAL
int  _CGBitmapGetPixelRGBAFloatComponents( struct CGBitmap *bitmap,
                                           struct CGPixelPoint point,
                                           float rgba[ 4]);


//
// Batch pixel read. Writes the pixels of `rect` as straight RGBA bytes into
// `bytes`, clipping the rect to the bitmap. Clipping packs: rows or columns
// that fall outside the bitmap are dropped and the surviving pixels are
// written from the start of `bytes`, so the result is always a compact
// clipped width x clipped height block, not an offset preserving picture of
// `rect`. `stride` is the distance between two destination lines, 0 means
// clipped width * 4. Returns 1 if pixels were written, 0 otherwise.
//
// Four component byte sources are shuffled and unpremultiplied in integers,
// so a readback of e.g. a native ARGB32 framebuffer never enters the float
// representation that _CGBitmapGetPixelRGBAFloatComponents uses.
//
MULLE__BITMAP_GLOBAL
int   CGBitmapGetRGBABytes( struct CGBitmap bitmap,
                            struct CGPixelRect rect,
                            void *bytes,
                            NSInteger stride);

MULLE__BITMAP_GLOBAL
void   CGBitmapColorAverage1x1AtPoint( struct CGBitmap bitmap, float x, float y, float rgba[ 4]);


#endif
