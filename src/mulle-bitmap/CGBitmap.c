//
//  CGBitmap.c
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
#include "CGBitmap.h"

#include "CGBitmap+STBImage.h"

#include <math.h>



// used by all byte writers, so that every byte path rounds to nearest the
// same way a CGBitmapGetRGBABytes readback does
//
static unsigned char   byteFromFloatComponent( float value);


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeByteRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;
   float    mono;

   (void) encoding;

   mono     = *p++ / 255.0f;
   rgba[ 0] = mono;
   rgba[ 1] = mono;
   rgba[ 2] = mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeByteWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;
   float    mono;

   (void) encoding;

   // little 'f's really make a difference in generated code!
   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = byteFromFloatComponent( mono);
   return( p);
}


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeFloatRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;
   float   mono;

   (void) encoding;

   mono     = *p++;
   rgba[ 0] = mono;
   rgba[ 1] = mono;
   rgba[ 2] = mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeFloatWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;
   float   mono;

   (void) encoding;

   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = mono;
   return( p);
}


static void   *RGBBytesRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;

   (void) encoding;

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *RGBBytesWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;

   (void) encoding;

   *p++ = byteFromFloatComponent( rgba[ 0] * rgba[ 3]); // premultiply alpha
   *p++ = byteFromFloatComponent( rgba[ 1] * rgba[ 3]);
   *p++ = byteFromFloatComponent( rgba[ 2] * rgba[ 3]);
   return( p);
}


static void   *RGBFloatsRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;

   (void) encoding;

   rgba[ 0] = *p++;
   rgba[ 1] = *p++;
   rgba[ 2] = *p++;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBFloatsWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;

   (void) encoding;

   *p++ = rgba[ 0] * rgba[ 3];  // premultiply alpha
   *p++ = rgba[ 1] * rgba[ 3];
   *p++ = rgba[ 2] * rgba[ 3];
   return( p);
}


//
// Four-channel reads and writes are channel-order aware. The float array is
// always canonical straight-alpha RGBA. If the encoding is marked as
// premultiplied, readers unpremultiply and writers premultiply.
//
static void   *RGBAOrderBytesRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;
   float     a;
   float     b;
   float     g;
   float     r;

   switch( CGBitmapEncodingGetChannelOrder( encoding))
   {
   case CGBitmapEncodingChannelOrderBGRA :
      b = p[ 0] / 255.0f;
      g = p[ 1] / 255.0f;
      r = p[ 2] / 255.0f;
      a = p[ 3] / 255.0f;
      break;

   case CGBitmapEncodingChannelOrderARGB :
      a = p[ 0] / 255.0f;
      r = p[ 1] / 255.0f;
      g = p[ 2] / 255.0f;
      b = p[ 3] / 255.0f;
      break;

   case CGBitmapEncodingChannelOrderABGR :
      a = p[ 0] / 255.0f;
      b = p[ 1] / 255.0f;
      g = p[ 2] / 255.0f;
      r = p[ 3] / 255.0f;
      break;

   default :
      r = p[ 0] / 255.0f;
      g = p[ 1] / 255.0f;
      b = p[ 2] / 255.0f;
      a = p[ 3] / 255.0f;
      break;
   }

   if( CGBitmapEncodingIsPremultipliedAlpha( encoding))
   {
      if( a > 0.0f)
      {
         r /= a;
         g /= a;
         b /= a;
      }
      else
         r = g = b = 0.0f;
   }

   rgba[ 0] = r;
   rgba[ 1] = g;
   rgba[ 2] = b;
   rgba[ 3] = a;
   return( p + 4);
}


static void   *RGBAOrderBytesWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   uint8_t   *p = p_in;
   float     a;
   float     b;
   float     g;
   float     r;

   r = rgba[ 0];
   g = rgba[ 1];
   b = rgba[ 2];
   a = rgba[ 3];

   if( CGBitmapEncodingIsPremultipliedAlpha( encoding))
   {
      r *= a;
      g *= a;
      b *= a;
   }

   switch( CGBitmapEncodingGetChannelOrder( encoding))
   {
   case CGBitmapEncodingChannelOrderBGRA :
      p[ 0] = byteFromFloatComponent( b);
      p[ 1] = byteFromFloatComponent( g);
      p[ 2] = byteFromFloatComponent( r);
      p[ 3] = byteFromFloatComponent( a);
      break;

   case CGBitmapEncodingChannelOrderARGB :
      p[ 0] = byteFromFloatComponent( a);
      p[ 1] = byteFromFloatComponent( r);
      p[ 2] = byteFromFloatComponent( g);
      p[ 3] = byteFromFloatComponent( b);
      break;

   case CGBitmapEncodingChannelOrderABGR :
      p[ 0] = byteFromFloatComponent( a);
      p[ 1] = byteFromFloatComponent( b);
      p[ 2] = byteFromFloatComponent( g);
      p[ 3] = byteFromFloatComponent( r);
      break;

   default :
      p[ 0] = byteFromFloatComponent( r);
      p[ 1] = byteFromFloatComponent( g);
      p[ 2] = byteFromFloatComponent( b);
      p[ 3] = byteFromFloatComponent( a);
      break;
   }

   return( p + 4);
}


static void   *RGBAOrderFloatsRead( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;
   float   a;
   float   b;
   float   g;
   float   r;

   switch( CGBitmapEncodingGetChannelOrder( encoding))
   {
   case CGBitmapEncodingChannelOrderBGRA :
      b = p[ 0];
      g = p[ 1];
      r = p[ 2];
      a = p[ 3];
      break;

   case CGBitmapEncodingChannelOrderARGB :
      a = p[ 0];
      r = p[ 1];
      g = p[ 2];
      b = p[ 3];
      break;

   case CGBitmapEncodingChannelOrderABGR :
      a = p[ 0];
      b = p[ 1];
      g = p[ 2];
      r = p[ 3];
      break;

   default :
      r = p[ 0];
      g = p[ 1];
      b = p[ 2];
      a = p[ 3];
      break;
   }

   if( CGBitmapEncodingIsPremultipliedAlpha( encoding))
   {
      if( a > 0.0f)
      {
         r /= a;
         g /= a;
         b /= a;
      }
      else
         r = g = b = 0.0f;
   }

   rgba[ 0] = r;
   rgba[ 1] = g;
   rgba[ 2] = b;
   rgba[ 3] = a;
   return( p + 4);
}


static void   *RGBAOrderFloatsWrite( void *p_in, float rgba[ 4], CGBitmapEncoding encoding)
{
   float   *p = p_in;
   float   a;
   float   b;
   float   g;
   float   r;

   r = rgba[ 0];
   g = rgba[ 1];
   b = rgba[ 2];
   a = rgba[ 3];

   if( CGBitmapEncodingIsPremultipliedAlpha( encoding))
   {
      r *= a;
      g *= a;
      b *= a;
   }

   switch( CGBitmapEncodingGetChannelOrder( encoding))
   {
   case CGBitmapEncodingChannelOrderBGRA :
      p[ 0] = b;
      p[ 1] = g;
      p[ 2] = r;
      p[ 3] = a;
      break;

   case CGBitmapEncodingChannelOrderARGB :
      p[ 0] = a;
      p[ 1] = r;
      p[ 2] = g;
      p[ 3] = b;
      break;

   case CGBitmapEncodingChannelOrderABGR :
      p[ 0] = a;
      p[ 1] = b;
      p[ 2] = g;
      p[ 3] = r;
      break;

   default :
      p[ 0] = r;
      p[ 1] = g;
      p[ 2] = b;
      p[ 3] = a;
      break;
   }

   return( p + 4);
}


typedef void  *(*IO_function_t)( void *bytes, float rgba[ 4], CGBitmapEncoding encoding);

static IO_function_t  IOFunctionForReadingEncoding( CGBitmapEncoding encoding)
{
   switch( CGBitmapEncodingGetNumberOfColorComponents( encoding))
   {
   case 1 : return( CGBitmapEncodingIsFP( encoding)
                     ? MonochromeFloatRead
                     : MonochromeByteRead);
   case 3 : return( CGBitmapEncodingIsFP( encoding)
                     ? RGBFloatsRead
                     : RGBBytesRead);
   case 4 : return( CGBitmapEncodingIsFP( encoding)
                     ? RGBAOrderFloatsRead
                     : RGBAOrderBytesRead);
   }
   return( 0);
}


static IO_function_t  IOFunctionForWritingEncoding( CGBitmapEncoding encoding)
{
   switch( CGBitmapEncodingGetNumberOfColorComponents( encoding))
   {
   case 1 : return( CGBitmapEncodingIsFP( encoding)
                     ? MonochromeFloatWrite
                     : MonochromeByteWrite);
   case 3 : return( CGBitmapEncodingIsFP( encoding)
                     ? RGBFloatsWrite
                     : RGBBytesWrite);
   case 4 : return( CGBitmapEncodingIsFP( encoding)
                     ? RGBAOrderFloatsWrite
                     : RGBAOrderBytesWrite);
   }
   return( 0);
}


struct CGBitmapLineIterator
{
   uint8_t     *curr;
   uint8_t     *sentinel;
   NSInteger   offset;
   NSUInteger  lineSize;
};

static void   CGBitmapLineIteratorInit( struct CGBitmapLineIterator *p,
                                        struct CGBitmapInfo info,
                                        void *bytes)
{
   CGBitmapEncoding        encoding;
   NSInteger               stride;

   encoding     = CGBitmapInfoGetEncoding( info);
   stride       = CGBitmapInfoGetStride( info);

   p->curr      = bytes;
   p->lineSize  = CGBitmapInfoGetLineLength( info);

   if( CGBitmapEncodingIsFlipped( encoding))
   {
      p->sentinel = &p->curr[ CGBitmapInfoGetLineByteOffset( info, -1)];
      p->curr    += CGBitmapInfoGetLineByteOffset( info, info.size.height - 1);
      // after we consumed a line, move back to where we started and then
      // subtract the stride to get to the previous line
      p->offset   = - (NSInteger) p->lineSize - stride;
   }
   else
   {
      p->offset   = stride -  p->lineSize;
      p->sentinel = &p->curr[ info.size.height * stride];
   }
}

static inline int   CGBitmapLineIteratorHasLines( struct CGBitmapLineIterator *p)
{
   return( p->curr != p->sentinel);
}

//
// Only works if src and dst are of same size
//
static inline void
   CGBitmapLineIteratorMemcpyLineIterator( struct CGBitmapLineIterator *dst,
                                           struct CGBitmapLineIterator *src)
{
   memcpy( dst->curr, src->curr, dst->lineSize);
   dst->curr = &dst->curr[ dst->lineSize + dst->offset];
   src->curr = &src->curr[ src->lineSize + src->offset];
}


//
// TODO: use dstIO for multiple pixels like  bunches of 16 or so, for less
//       overhead
//
// Only works if src and dst are of same size
//
static inline void
   CGBitmapLineIteratorIOCopyLineIterator( struct CGBitmapLineIterator *dst,
                                           IO_function_t dstIO,
                                           CGBitmapEncoding dstEncoding,
                                           struct CGBitmapLineIterator *src,
                                           IO_function_t srcIO,
                                           CGBitmapEncoding srcEncoding)
{
   float     rgba[ 4];
   uint8_t   *dstSentinel;

   dstSentinel = &dst->curr[ dst->lineSize];
   while( dst->curr < dstSentinel)
   {
      src->curr = (*srcIO)( src->curr, rgba, srcEncoding);
      dst->curr = (*dstIO)( dst->curr, rgba, dstEncoding);
   }

   src->curr = &src->curr[ src->offset];
   dst->curr = &dst->curr[ dst->offset];
}


enum
{
   NoChange       = 0,
   GeometryChange = 0x1,
   StrideChange   = 0x2,
   EncodingChange = 0x4
};


static void  _CGBitmapCopy( struct CGBitmap dstImage,
                            struct CGBitmap srcImage)
{
   CGBitmapEncoding              dstEncoding;
   CGBitmapEncoding              srcEncoding;
   IO_function_t                 dstIO;
   IO_function_t                 srcIO;
   struct CGBitmapInfo           srcInfo;
   struct CGBitmapInfo           dstInfo;
   struct CGBitmapLineIterator   dstRover;
   struct CGBitmapLineIterator   srcRover;

   srcInfo     = CGBitmapGetBitmapInfo( srcImage);
   dstInfo     = CGBitmapGetBitmapInfo( dstImage);
   srcEncoding = CGBitmapInfoGetEncoding( srcInfo);
   dstEncoding = CGBitmapInfoGetEncoding( dstInfo);
   dstIO       = IOFunctionForWritingEncoding( dstEncoding);
   srcIO       = IOFunctionForReadingEncoding( srcEncoding);

   //
   // MEMO: dstIO/srcIO are 0 for encodings outside the defined set. We don't
   //       check, because the memcpy path below never calls them and the only
   //       caller (CGBitmapConvert) sources encodings from the enum. An
   //       undefined encoding combined with a differing src/dst encoding
   //       would be a NULL call here.
   //
   CGBitmapLineIteratorInit( &dstRover, dstInfo, dstImage.bytes);
   CGBitmapLineIteratorInit( &srcRover, srcInfo, srcImage.bytes);

   //
   // the conversion is pretty lame: we convert to RGBA float and then
   // convert to what we want, if the encoding differs.
   //
   if( CGBitmapEncodingByRemovingFlipping( srcEncoding) ==
       CGBitmapEncodingByRemovingFlipping( dstEncoding))  // can just memcpy from top to bottom
   {
      while( CGBitmapLineIteratorHasLines( &dstRover))
         CGBitmapLineIteratorMemcpyLineIterator( &dstRover, &srcRover);
      return;
   }

   while( CGBitmapLineIteratorHasLines( &dstRover))
      CGBitmapLineIteratorIOCopyLineIterator( &dstRover, dstIO, dstEncoding,
                                              &srcRover, srcIO, srcEncoding);
}


// fall back code
static void  _CGBitmapConvert( struct CGBitmap dstImage,
                               struct CGBitmap srcImage)
{
   double                     dx, dy;
   double                     srcX, srcY;
   CGBitmapEncoding           dstEncoding;
   CGBitmapEncoding           srcEncoding;
   float                      rgba[ 4];
   int                        needsFlip;
   IO_function_t              dstIO;
   IO_function_t              srcIO;
   struct CGBitmapInfo        srcInfo;
   struct CGBitmapInfo        dstInfo;
   struct CGPixelPoint   dstPoint;
   struct CGPixelPoint   srcPoint;
   void                       *p;
   void                       *q;

   srcInfo     = CGBitmapGetBitmapInfo( srcImage);
   dstInfo     = CGBitmapGetBitmapInfo( dstImage);
   srcEncoding = CGBitmapInfoGetEncoding( srcInfo);
   dstEncoding = CGBitmapInfoGetEncoding( dstInfo);
   dstIO       = IOFunctionForWritingEncoding( dstEncoding);
   srcIO       = IOFunctionForReadingEncoding( srcEncoding);

   // we hafta scale. So the first shot is we just do a retarded sampling
   // of the nearest pixel. Would be nice to use OpenGL with a shader for this
   // but at this level we don't have it. Could do better, but won't for now
   // and the GPU should be used for this anyway

   dx = (double) srcInfo.size.width / dstInfo.size.width;
   dy = (double) srcInfo.size.height / dstInfo.size.height;

   // assume double is good enough to avoid precision errors here
   srcY = 0.0;

   needsFlip = CGBitmapEncodingIsFlipped( srcEncoding) ^ CGBitmapEncodingIsFlipped( dstEncoding);
   if( needsFlip)
   {
      dy   = - dy;
      srcY = (double) (srcInfo.size.height - 1);
   }

   for( dstPoint.y = 0; dstPoint.y < dstInfo.size.height; dstPoint.y++)
   {
      srcX         = 0.0;
      srcPoint.y   = (NSInteger) srcY;
      srcY        += dy;
      assert( srcPoint.y < srcInfo.size.height);
      q            = CGBitmapGetLineBytes( dstImage, dstPoint.y);

      for( dstPoint.x = 0; dstPoint.x < dstInfo.size.width; dstPoint.x++)
      {
         srcPoint.x = (NSInteger) srcX;
         srcX      += dx;
         assert( srcPoint.x < srcInfo.size.width);

         // TODO: could use a multi-pixel sampler to get a nicer
         //       interpolated color
         p = CGBitmapGetPixelBytes( srcImage, srcPoint);
         (*srcIO)( p, rgba, srcEncoding);
         q = (*dstIO)( q, rgba, dstEncoding);
      }
   }
}




// not "fast", but fairly small. Generally one does not use this routine
// that's a job OpenGL will do for us. But sometimes it can be convenient
// to have.
struct CGBitmap   CGBitmapConvert( struct CGBitmap srcImage,
                                   struct CGBitmapInfo dstInfo,
                                   struct mulle_allocator *allocator)
{
   int                   change;
   NSInteger             y;
   size_t                length;
   struct CGBitmap       dstImage;
   struct CGBitmapInfo   srcInfo;
   void                  *dstBytes;

   srcInfo = CGBitmapGetBitmapInfo( srcImage);

   if( srcInfo.size.width < 1 || srcInfo.size.height < 1)
      return( CGBitmapNull);
   if( dstInfo.size.width < 1 || dstInfo.size.height < 1)
      return( CGBitmapNull);

   change = NoChange;
   if( CGBitmapInfoGetEncoding( srcInfo) != CGBitmapInfoGetEncoding( dstInfo))
      change |= EncodingChange;
      // just a geometry change ?
   if( ! CGPixelSizeEqualToPixelSize( srcInfo.size, dstInfo.size))
      change |= GeometryChange;
   if( srcInfo.stride != dstInfo.stride)
      change |= StrideChange;
      // just a stride change

   allocator = allocator ? allocator : &mulle_default_allocator;
   length    = CGBitmapInfoGetAllocationLength( dstInfo);
   dstBytes  = mulle_allocator_malloc( allocator, length);
   dstImage  = CGBitmapMake( dstBytes, dstInfo, allocator);

   switch( change)
   {
   case NoChange     : 
      memcpy( dstBytes, srcImage.bytes, length);
      return( dstImage);

   case StrideChange : // just reorganize
      length = CGBitmapInfoGetLineLength( dstInfo);
      for( y = 0; y < dstInfo.size.height; y++)
      {
         memcpy( CGBitmapGetLineBytes( dstImage, y),
                 CGBitmapGetLineBytes( srcImage, y),
                 length);
      }
      return( dstImage);

   case EncodingChange                : 
   case StrideChange | EncodingChange : // just reorganize
      //
      // the conversion is pretty lame: we convert to RGBA float and then
      // convert to what we want, if the encoding differs.
      // TODO: use STB if available ?
      if( CGPixelSizeEqualToPixelSize( dstInfo.size, srcImage.info.size))
      {
         _CGBitmapCopy( dstImage, srcImage);
         return( dstImage);
      }

   default : ; // fall thru
   }

   // TODO: for geometry changes to a different encoding (like grayscale)
   //       first do the grayscale conversion (lame code) then the geometry
   //       change (STB code)
   //
#ifndef MULLE_BITMAP_NO_STB_IMAGE_RESIZE
   if( _CGBitmapConvertSTB( dstImage, srcImage))
      return( dstImage);
#endif
   _CGBitmapConvert( dstImage, srcImage);
   return( dstImage);
}


static inline struct CGPixelRect   CGPixelRectStandardize( struct CGPixelRect  r)
{
   if( r.size.width < 0)
   {
      r.origin.x   += r.size.width;
      r.size.width  = -r.size.width;
   }

   if( r.size.height < 0)
   {
      r.origin.y    += r.size.height;
      r.size.height  = -r.size.height;
   }
   return( r);
}



struct CGPixelRect   CGPixelRectIntersection( struct CGPixelRect r1,
                                              struct CGPixelRect r2)
{
   NSInteger  x1, y1, x2, y2;

   r1 = CGPixelRectStandardize( r1);
   r2 = CGPixelRectStandardize( r2);

   if( r1.origin.x < r2.origin.x)
   {
      if( r1.origin.x + r1.size.width < r2.origin.x)
         return( CGPixelRectNull);

      x1 = NSIntegerMinimum( r1.origin.x + r1.size.width, r2.origin.x);
      x2 = NSIntegerMinimum( r1.origin.x + r1.size.width, r2.origin.x + r2.size.width);
   }
   else
   {
      if( r2.origin.x + r2.size.width < r1.origin.x)
         return( CGPixelRectNull);

      x1 = NSIntegerMinimum( r2.origin.x + r2.size.width, r1.origin.x);
      x2 = NSIntegerMinimum( r2.origin.x + r2.size.width, r1.origin.x + r1.size.width);
   }

   if( r1.origin.y < r2.origin.y)
   {
      if ( r1.origin.y + r1.size.height < r2.origin.y)
         return( CGPixelRectNull);

      y1 = NSIntegerMinimum( r1.origin.y + r1.size.height, r2.origin.y);
      y2 = NSIntegerMinimum( r1.origin.y + r1.size.height, r2.origin.y + r2.size.height);
   }
   else
   {
      if( r2.origin.y + r2.size.height < r1.origin.y)
         return( CGPixelRectNull);

      y1 = NSIntegerMinimum( r2.origin.y + r2.size.height, r1.origin.y);
      y2 = NSIntegerMinimum( r2.origin.y + r2.size.height, r1.origin.y + r1.size.height);
   }

   return( CGPixelRectMake( x1, y1, x2 - x1, y2 - y1));
}


struct CGPixelRect   CGPixelRectUnion( struct CGPixelRect r1,
                                       struct CGPixelRect r2)
{
   NSInteger x1, y1, x2, y2;

    r1 = CGPixelRectStandardize( r1);
    r2 = CGPixelRectStandardize( r2);

    if (r1.origin.x < r2.origin.x) {
        x1 = r1.origin.x;
    } else {
        x1 = r2.origin.x;
    }
    if (r1.origin.y < r2.origin.y) {
        y1 = r1.origin.y;
    } else {
        y1 = r2.origin.y;
    }

    if (r1.origin.x + r1.size.width > r2.origin.x + r2.size.width) {
        x2 = r1.origin.x + r1.size.width;
    } else {
        x2 = r2.origin.x + r2.size.width;
    }
    if (r1.origin.y + r1.size.height > r2.origin.y + r2.size.height) {
        y2 = r1.origin.y + r1.size.height;
    } else {
        y2 = r2.origin.y + r2.size.height;
    }

    return( CGPixelRectMake( x1, y1, x2 - x1, y2 - y1));
}


int  _CGBitmapGetPixelRGBAFloatComponents( struct CGBitmap *bitmap,
                                           struct CGPixelPoint point,
                                           float rgba[ 4])
{
   NSInteger         stride;
   CGBitmapEncoding  encoding;
   IO_function_t     srcIO;
   void              *bytes;
   void              *pixel;

   if( point.x < 0 || point.y < 0 || point.x >= bitmap->info.size.width || point.y >= bitmap->info.size.height)
      goto fail;

   encoding = bitmap->info.encoding;
   stride   = bitmap->info.stride;
   bytes    = bitmap->bytes;

   if( CGBitmapEncodingIsFlipped( encoding))
   {
      encoding = CGBitmapEncodingByFlipping( encoding);
      bytes    = &((char *) bitmap->bytes)[ (bitmap->info.size.height - 1) * stride];
      stride   = - stride;
   }

   srcIO = IOFunctionForReadingEncoding( encoding);
   if( ! srcIO)
      goto fail;

   pixel = (char *) bytes + (point.y * stride) +
           (point.x * CGBitmapEncodingGetPixelSize( encoding));
   (*srcIO)( pixel, rgba, encoding);
   return( 1);

fail:
   rgba[ 0] = 0.0f;
   rgba[ 1] = 0.0f;
   rgba[ 2] = 0.0f;
   rgba[ 3] = 0.0f;
   return( 0);
}


//
// A float colour component to a byte, clamped. Same rounding as
// byteFromColorComponent in MulleCGCairo, so both produce identical bytes.
//
static unsigned char   byteFromFloatComponent( float value)
{
   assert( isfinite( value));  // a non-finite sample is a bug further up

   if( value <= 0.0f)
      return( 0);
   if( value >= 1.0f)
      return( 255);
   return( (unsigned char) (value * 255.0f + 0.5f));
}


//
// A premultiplied byte component back to straight alpha, clamped. value is
// in [0, alpha], the result is (value / alpha) * 255 rounded to nearest,
// which is what the float path computes as value * 255 + 0.5 truncated.
//
static unsigned char   unpremultiplyByte( unsigned int value, unsigned int alpha)
{
   unsigned int   result;

   result = (2u * value * 255u + alpha) / (2u * alpha);
   return( result > 255u ? 255 : (unsigned char) result);
}


//
// One four component byte pixel to straight RGBA bytes.
//
static void   RGBAOrderBytesToRGBABytes( unsigned char *dst,
                                         unsigned char *src,
                                         int channelOrder,
                                         int premultiplied)
{
   unsigned char   r;
   unsigned char   g;
   unsigned char   b;
   unsigned char   a;

   switch( channelOrder)
   {
   case CGBitmapEncodingChannelOrderBGRA :
      b = src[ 0];
      g = src[ 1];
      r = src[ 2];
      a = src[ 3];
      break;

   case CGBitmapEncodingChannelOrderARGB :
      a = src[ 0];
      r = src[ 1];
      g = src[ 2];
      b = src[ 3];
      break;

   case CGBitmapEncodingChannelOrderABGR :
      a = src[ 0];
      b = src[ 1];
      g = src[ 2];
      r = src[ 3];
      break;

   default :
      r = src[ 0];
      g = src[ 1];
      b = src[ 2];
      a = src[ 3];
      break;
   }

   if( premultiplied && a != 255)
   {
      if( ! a)
      {
         r = g = b = 0;
      }
      else
      {
         r = unpremultiplyByte( r, a);
         g = unpremultiplyByte( g, a);
         b = unpremultiplyByte( b, a);
      }
   }

   dst[ 0] = r;
   dst[ 1] = g;
   dst[ 2] = b;
   dst[ 3] = a;
}


int   CGBitmapGetRGBABytes( struct CGBitmap bitmap,
                            struct CGPixelRect rect,
                            void *bytes,
                            NSInteger stride)
{
   struct CGBitmapInfo   info;
   CGBitmapEncoding      encoding;
   IO_function_t         srcIO;
   unsigned char         *src;
   unsigned char         *dstLine;
   unsigned char         *dst;
   unsigned char         *p;
   NSInteger             pixelSize;
   NSInteger             rowStride;
   NSInteger             x0;
   NSInteger             y0;
   NSInteger             w;
   NSInteger             h;
   NSInteger             y;
   NSInteger             x;
   int                   channelOrder;
   int                   premultiplied;
   int                   fast;
   float                 rgba[ 4];

   if( ! bytes || CGBitmapIsNull( bitmap))
      return( 0);

   info = bitmap.info;
   x0   = rect.origin.x;
   y0   = rect.origin.y;
   w    = rect.size.width;
   h    = rect.size.height;

   if( w < 1 || h < 1)
      return( 0);

   if( x0 < 0)
   {
      w += x0;
      x0 = 0;
   }
   if( y0 < 0)
   {
      h += y0;
      y0 = 0;
   }
   if( x0 + w > info.size.width)
      w = info.size.width - x0;
   if( y0 + h > info.size.height)
      h = info.size.height - y0;
   if( w < 1 || h < 1)
      return( 0);

   if( ! stride)
      stride = w * 4;

   //
   // flipped encodings are read bottom to top, so start at the last line and
   // walk backwards
   //
   encoding  = info.encoding;
   src       = bitmap.bytes;
   rowStride = info.stride;
   if( CGBitmapEncodingIsFlipped( encoding))
   {
      encoding  = CGBitmapEncodingByFlipping( encoding);
      src       = &((unsigned char *) bitmap.bytes)[ (info.size.height - 1) * info.stride];
      rowStride = - info.stride;
   }

   pixelSize = CGBitmapEncodingGetPixelSize( encoding);
   fast      = CGBitmapEncodingGetNumberOfColorComponents( encoding) == 4 &&
               ! CGBitmapEncodingIsFP( encoding);
   if( fast)
   {
      channelOrder  = CGBitmapEncodingGetChannelOrder( encoding);
      premultiplied = CGBitmapEncodingIsPremultipliedAlpha( encoding);
   }
   else
   {
      srcIO = IOFunctionForReadingEncoding( encoding);
      if( ! srcIO)
         return( 0);
   }

   for( y = 0; y < h; y++)
   {
      p       = src + (y0 + y) * rowStride + x0 * pixelSize;
      dstLine = &((unsigned char *) bytes)[ y * stride];
      dst     = dstLine;

      if( fast)
      {
         for( x = 0; x < w; x++)
         {
            RGBAOrderBytesToRGBABytes( dst, p, channelOrder, premultiplied);
            p   += 4;
            dst += 4;
         }
      }
      else
      {
         for( x = 0; x < w; x++)
         {
            (*srcIO)( p, rgba, encoding);
            dst[ 0] = byteFromFloatComponent( rgba[ 0]);
            dst[ 1] = byteFromFloatComponent( rgba[ 1]);
            dst[ 2] = byteFromFloatComponent( rgba[ 2]);
            dst[ 3] = byteFromFloatComponent( rgba[ 3]);
            p   += pixelSize;
            dst += 4;
         }
      }
   }

   return( 1);
}


void   CGBitmapColorAverage1x1AtPoint( struct CGBitmap bitmap, float fp_x, float fp_y, float rgba[ 4])
{
   float       pixels[ 2][ 2][ 4];
   float       weights[ 2][ 2];
   NSInteger   x;
   NSInteger   y;
   float       frac_x;
   float       frac_y;

   if( CGBitmapIsNull( bitmap))
   {
      rgba[ 0] = 0;
      rgba[ 1] = 0;
      rgba[ 2] = 0;
      rgba[ 3] = 0;
      return;
   }

   x = (NSInteger) floorf( fp_x);
   y = (NSInteger) floorf( fp_y);

   frac_x = (fp_x < 0) ? 1.0 + fmodf( fp_x, 1.0) : fmodf( fp_x, 1.0);
   frac_y = (fp_y < 0) ? 1.0 + fmodf( fp_y, 1.0) : fmodf( fp_y, 1.0);

   memset( weights, 0, sizeof( weights));

   if( _CGBitmapGetPixelRGBAFloatComponents( &bitmap, CGPixelPointMake(     x, y),     pixels[ 0][ 0]))
      weights[ 0][ 0] = (1.0 - frac_x) * (1.0 - frac_y);
   if( _CGBitmapGetPixelRGBAFloatComponents( &bitmap, CGPixelPointMake( x + 1, y),     pixels[ 0][ 1]))
      weights[ 0][ 1] = frac_x         * (1.0 - frac_y);
   if( _CGBitmapGetPixelRGBAFloatComponents( &bitmap, CGPixelPointMake(     x, y + 1), pixels[ 1][ 0]))
      weights[ 1][ 0] = (1.0 - frac_x) * frac_y;
   if( _CGBitmapGetPixelRGBAFloatComponents( &bitmap, CGPixelPointMake( x + 1, y + 1), pixels[ 1][ 1]))
      weights[ 1][ 1] = frac_x         * frac_y;

   rgba[ 0] = pixels[ 0][ 0][ 0] * weights[ 0][ 0]
              + pixels[ 0][ 1][ 0] * weights[ 0][ 1]
              + pixels[ 1][ 0][ 0] * weights[ 1][ 0]
              + pixels[ 1][ 1][ 0] * weights[ 1][ 1];

   rgba[ 1] = pixels[ 0][ 0][ 1] * weights[ 0][ 0]
              + pixels[ 0][ 1][ 1] * weights[ 0][ 1]
              + pixels[ 1][ 0][ 1] * weights[ 1][ 0]
              + pixels[ 1][ 1][ 1] * weights[ 1][ 1];

   rgba[ 2] = pixels[ 0][ 0][ 2] * weights[ 0][ 0]
              + pixels[ 0][ 1][ 2] * weights[ 0][ 1]
              + pixels[ 1][ 0][ 2] * weights[ 1][ 0]
              + pixels[ 1][ 1][ 2] * weights[ 1][ 1];

   rgba[ 3] = pixels[ 0][ 0][ 3] * weights[ 0][ 0]
              + pixels[ 0][ 1][ 3] * weights[ 0][ 1]
              + pixels[ 1][ 0][ 3] * weights[ 1][ 0]
              + pixels[ 1][ 1][ 3] * weights[ 1][ 1];
}


char   *CGBitmapEncodingUTF8String( CGBitmapEncoding encoding)
{
   // these two are the only "main" encodings in use
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             : return( "CGBitmapEncodingRGBABytes");
   case CGBitmapEncodingFlipYRGBABytes        : return( "CGBitmapEncodingFlipYRGBABytes");
   case CGBitmapEncodingRGBAFloats            : return( "CGBitmapEncodingRGBAFloats");
   case CGBitmapEncodingFlipYRGBAFloats       : return( "CGBitmapEncodingFlipYRGBAFloats");
   case CGBitmapEncodingMonochromeBytes       : return( "CGBitmapEncodingMonochromeBytes");
   case CGBitmapEncodingFlipYMonochromeBytes  : return( "CGBitmapEncodingFlipYMonochromeBytes");
   case CGBitmapEncodingMonochromeFloats      : return( "CGBitmapEncodingMonochromeFloats");
   case CGBitmapEncodingFlipYMonochromeFloats : return( "CGBitmapEncodingFlipYMonochromeFloats");
   case CGBitmapEncodingRGBBytes              : return( "CGBitmapEncodingRGBBytes");
   case CGBitmapEncodingFlipYRGBBytes         : return( "CGBitmapEncodingFlipYRGBBytes");
   case CGBitmapEncodingRGBFloats             : return( "CGBitmapEncodingRGBFloats");
   case CGBitmapEncodingFlipYRGBFloats        : return( "CGBitmapEncodingFlipYRGBFloats");

   case CGBitmapEncodingBGRABytes             : return( "CGBitmapEncodingBGRABytes");
   case CGBitmapEncodingFlipYBGRABytes        : return( "CGBitmapEncodingFlipYBGRABytes");
   case CGBitmapEncodingARGBBytes             : return( "CGBitmapEncodingARGBBytes");
   case CGBitmapEncodingFlipYARGBBytes        : return( "CGBitmapEncodingFlipYARGBBytes");
   case CGBitmapEncodingABGRBytes             : return( "CGBitmapEncodingABGRBytes");
   case CGBitmapEncodingFlipYABGRBytes        : return( "CGBitmapEncodingFlipYABGRBytes");

   case CGBitmapEncodingRGBAPremultipliedBytes           : return( "CGBitmapEncodingRGBAPremultipliedBytes");
   case CGBitmapEncodingFlipYRGBAPremultipliedBytes      : return( "CGBitmapEncodingFlipYRGBAPremultipliedBytes");
   case CGBitmapEncodingBGRAPremultipliedBytes           : return( "CGBitmapEncodingBGRAPremultipliedBytes");
   case CGBitmapEncodingFlipYBGRAPremultipliedBytes      : return( "CGBitmapEncodingFlipYBGRAPremultipliedBytes");
   case CGBitmapEncodingARGBPremultipliedBytes           : return( "CGBitmapEncodingARGBPremultipliedBytes");
   case CGBitmapEncodingFlipYARGBPremultipliedBytes      : return( "CGBitmapEncodingFlipYARGBPremultipliedBytes");
   case CGBitmapEncodingABGRPremultipliedBytes           : return( "CGBitmapEncodingABGRPremultipliedBytes");
   case CGBitmapEncodingFlipYABGRPremultipliedBytes      : return( "CGBitmapEncodingFlipYABGRPremultipliedBytes");
   }
   return( "???");
}


