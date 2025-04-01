#include "CGBitmap.h"

#include <math.h>


//
//
//
#ifndef NO_STB_IMAGE_RESIZE
# ifndef NO_STB_IMAGE_RESIZE_IMPLEMENTATION
#  define STB_IMAGE_RESIZE_IMPLEMENTATION
# endif

# include <stb_image_resize2.h>
#endif


static void   stbir_image_allocator_free( void *block, struct mulle_allocator *allocator)
{
   STBIR_FREE( block, 0);
}


// the stbi_image allocator is just there for freeing resized image data
struct mulle_allocator   mulle_stbir_allocator =
{
   .calloc  = (void *(*)( size_t, size_t, struct mulle_allocator *)) abort,
   .realloc = (void *(*)( void *, size_t, struct mulle_allocator *)) abort,
   .free    = stbir_image_allocator_free,
   .fail    = mulle_allocation_fail
};




// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeByteRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;
   float    mono;

   mono     = *p++ / 255.0f;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeByteWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;
   float    mono;

   // little 'f's really make a difference in generated code!
   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = (uint8_t) (mono * 255.0f);
   return( p);
}


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeFloatRead( void *p_in, float rgba[ 4])
{
   float   *p = p_in;
   float   mono;

   mono     = *p++ / 255.0f;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeFloatWrite( void *p_in, float rgba[ 4])
{
   float   *p = p_in;
   float   mono;

   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = mono;
   return( p);
}


static void   *RGBBytesRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *RGBBytesWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   *p++ = (uint8_t) (rgba[ 0] * rgba[ 3] * 255.0f); // premultiply alpha
   *p++ = (uint8_t) (rgba[ 1] * rgba[ 3] * 255.0f);
   *p++ = (uint8_t) (rgba[ 2] * rgba[ 3] * 255.0f);
   return( p);
}


static void   *RGBFloatsRead( void *p_in, float rgba[ 4])
{
   float   *p = p_in;

   rgba[ 0] = *p++;
   rgba[ 1] = *p++;
   rgba[ 2] = *p++;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBFloatsWrite( void *p_in, float rgba[ 4])
{
   float   *p = p_in;

   *p++ = rgba[ 0] * rgba[ 3];  // premultiply alpha
   *p++ = rgba[ 1] * rgba[ 3];
   *p++ = rgba[ 2] * rgba[ 3];
   return( p);
}

// problem here, endianness...
static void   *RGBAFloatsRead( void *p_in, float rgba[ 4])
{
   memcpy( rgba, p_in, sizeof( float[ 4]));
   return( ((uint8_t *) p_in) + sizeof( float[ 4]));
}


static void   *RGBAFloatsWrite( void *p_in, float rgba[ 4])
{
   memcpy( p_in, rgba, sizeof( float[ 4]));
   return( ((uint8_t *) p_in) + sizeof( float[ 4]));
}


static void   *RGBABytesRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = *p++ / 255.0f;
   return( p);
}


static void   *RGBABytesWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   *p++ = (uint8_t) (rgba[ 0] * 255.0f);
   *p++ = (uint8_t) (rgba[ 1] * 255.0f);
   *p++ = (uint8_t) (rgba[ 2] * 255.0f);
   *p++ = (uint8_t) (rgba[ 3] * 255.0f);
   return( p);
}


typedef void  *(*IO_function_t)( void *bytes, float rgba[ 4]);

static IO_function_t  IOFunctionForReadingEncoding( enum CGBitmapEncoding encoding)
{
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             :
   case CGBitmapEncodingFlipYRGBABytes        : return( RGBABytesRead);
   case CGBitmapEncodingRGBAFloats            :
   case CGBitmapEncodingFlipYRGBAFloats       : return( RGBAFloatsRead);
   case CGBitmapEncodingMonochromeBytes       :
   case CGBitmapEncodingFlipYMonochromeBytes  : return( MonochromeByteRead);
   case CGBitmapEncodingMonochromeFloats      :
   case CGBitmapEncodingFlipYMonochromeFloats : return( MonochromeFloatRead);
   case CGBitmapEncodingRGBBytes              :
   case CGBitmapEncodingFlipYRGBBytes         : return( RGBBytesRead);
   case CGBitmapEncodingRGBFloats             :
   case CGBitmapEncodingFlipYRGBFloats        : return( RGBFloatsRead);
   }
   return( 0);
}


static IO_function_t  IOFunctionForWritingEncoding( enum CGBitmapEncoding encoding)
{
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             :
   case CGBitmapEncodingFlipYRGBABytes        : return( RGBABytesWrite);
   case CGBitmapEncodingRGBAFloats            :
   case CGBitmapEncodingFlipYRGBAFloats       : return( RGBAFloatsWrite);
   case CGBitmapEncodingMonochromeBytes       :
   case CGBitmapEncodingFlipYMonochromeBytes  : return( MonochromeByteWrite);
   case CGBitmapEncodingMonochromeFloats      :
   case CGBitmapEncodingFlipYMonochromeFloats : return( MonochromeFloatWrite);
   case CGBitmapEncodingRGBBytes              :
   case CGBitmapEncodingFlipYRGBBytes         : return( RGBBytesWrite);
   case CGBitmapEncodingRGBFloats             :
   case CGBitmapEncodingFlipYRGBFloats        : return( RGBFloatsWrite);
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
   enum CGBitmapEncoding   encoding;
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
                                           struct CGBitmapLineIterator *src,
                                           IO_function_t srcIO)
{
   float     rgba[ 4];
   uint8_t   *dstSentinel;

   dstSentinel = &dst->curr[ dst->lineSize];
   while( dst->curr < dstSentinel)
   {
      src->curr = (*srcIO)( src->curr, rgba);
      dst->curr = (*dstIO)( dst->curr, rgba);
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
   enum CGBitmapEncoding         dstEncoding;
   enum CGBitmapEncoding         srcEncoding;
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
      CGBitmapLineIteratorIOCopyLineIterator( &dstRover, dstIO,
                                              &srcRover, srcIO);
}


// fall back code
static void  _CGBitmapConvert( struct CGBitmap dstImage,
                               struct CGBitmap srcImage)
{
   double                     dx, dy;
   double                     srcX, srcY;
   enum CGBitmapEncoding      dstEncoding;
   enum CGBitmapEncoding      srcEncoding;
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
         (*srcIO)( p, rgba);
         q = (*dstIO)( q, rgba);
      }
   }
}


#ifndef NO_STB_IMAGE_RESIZE

static inline stbir_pixel_layout   CGBitmapEncodingGetSTBPixelLayout( CGBitmapEncoding encoding)
{
   switch( CGBitmapEncodingGetNumberOfColorComponents( encoding))
   {
   case CGBitmapEncodingMonochromeFloats :
   case CGBitmapEncodingMonochromeBytes :
      return( STBIR_1CHANNEL);

   case CGBitmapEncodingRGBBytes :
   case CGBitmapEncodingRGBFloats :
      return( STBIR_RGB);

   case CGBitmapEncodingRGBAFloats :
   case CGBitmapEncodingRGBABytes :
      return( STBIR_RGBA);

   default :
      return( 0);
   }
}


static inline stbir_datatype   CGBitmapEncodingGetSTBDatatype( CGBitmapEncoding encoding)
{
   if( CGBitmapEncodingIsFP( encoding))
      return( STBIR_TYPE_FLOAT);
   return( STBIR_TYPE_UINT8);
}


static int  _CGBitmapConvertSTB( struct CGBitmap dstImage, struct CGBitmap srcImage)
{
   STBIR_RESIZE   resize;

   stbir_resize_init( &resize,
                      srcImage.bytes,
                      srcImage.info.size.width,
                      srcImage.info.size.height,
                      srcImage.info.stride,
                      dstImage.bytes,
                      dstImage.info.size.width,
                      dstImage.info.size.height,
                      dstImage.info.stride,
                      STBIR_RGBA,        // default, changed below
                      STBIR_TYPE_UINT8); // default, changed below

   // MEMO: we could also do "blits" of parts of the bitmap with stb...
   stbir_set_datatypes( &resize,
                        CGBitmapEncodingGetSTBDatatype( srcImage.info.encoding),
                        CGBitmapEncodingGetSTBDatatype( dstImage.info.encoding));
   stbir_set_pixel_layouts( &resize,
                            CGBitmapEncodingGetSTBPixelLayout( srcImage.info.encoding),
                            CGBitmapEncodingGetSTBPixelLayout( dstImage.info.encoding));

   return( stbir_resize_extended( &resize));
}

#endif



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
#ifndef NO_STB_IMAGE_RESIZE
   if( _CGBitmapConvertSTB( dstImage, srcImage) == 0)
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
   NSInteger          stride;
   CGBitmapEncoding   encoding;
   void               *bytes;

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

   switch( encoding)
   {
   case CGBitmapEncodingMonochromeBytes   :
      {
         unsigned char   *pixel;

         pixel    = (unsigned char *) bytes + (point.y * stride) + point.x;
         rgba[ 0] =
         rgba[ 1] =
         rgba[ 2] = pixel[ 0] / 255.0;
         rgba[ 3] = 1.0f;
         return( 1);
      }
   case CGBitmapEncodingRGBBytes   :
      {
         unsigned char *pixel;

         pixel    = (unsigned char *) bytes + (point.y * stride) + (point.x * 3);
         rgba[ 0] = pixel[ 0] / 255.0;
         rgba[ 1] = pixel[ 1] / 255.0;
         rgba[ 2] = pixel[ 2] / 255.0;
         rgba[ 3] = 1.0f;
         return( 1);
      }

   case CGBitmapEncodingRGBABytes  :
      {
         unsigned char *pixel;

         pixel    = (unsigned char *) bytes + (point.y * stride) + (point.x * 4);
         rgba[ 0] = pixel[ 0] / 255.0;
         rgba[ 1] = pixel[ 1] / 255.0;
         rgba[ 2] = pixel[ 2] / 255.0;
         rgba[ 3] = pixel[ 3] / 255.0;
         return( 1);
      }

   case CGBitmapEncodingMonochromeFloats  :
      {
         float   *pixel;

         pixel    = (float *) ((char *) bytes + (point.y * stride)) + point.x;
         rgba[ 0] =
         rgba[ 1] =
         rgba[ 2] = pixel[ 0];
         rgba[ 3] = 1.0f;
         return( 1);
      }

   case CGBitmapEncodingRGBFloats  :
      {
         float   *pixel;

         pixel    = (float *) ((char *) bytes + (point.y * stride)) + (point.x * 3);
         rgba[ 0] = pixel[ 0];
         rgba[ 1] = pixel[ 1];
         rgba[ 2] = pixel[ 2];
         rgba[ 3] = 1.0f;
         return( 1);
      }

   case CGBitmapEncodingRGBAFloats :
      {
         float   *pixel;

         pixel    = (float *) ((char *) bytes + (point.y * stride)) + (point.x * 4);
         rgba[ 0] = pixel[ 0];
         rgba[ 1] = pixel[ 1];
         rgba[ 2] = pixel[ 2];
         rgba[ 3] = pixel[ 3];
         return( 1);
      }
   }

fail:
   rgba[ 0] = 0.0f;
   rgba[ 1] = 0.0f;
   rgba[ 2] = 0.0f;
   rgba[ 3] = 0.0f;
   return( 0);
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
   }
   return( "???");
}


