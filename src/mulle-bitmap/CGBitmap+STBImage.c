//
//  CGBitmap+STBImage.c
//  mulle-bitmap
//
//  Copyright (c) 2025 Nat! - Mulle kybernetiK.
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
#include "CGBitmap+STBImage.h"

#include <stdio.h>

// Check the stb_image_resize2.h and stb_image.h for more details about
// these defined and other compiler flags:
//
// define STBI_SSE2
// define STBI_NEON
// define STBIR_SSE2
// define STBIR_NEON
//
// these defines are probably useful to set depending on architecture,
// let cmake do this... BUT! then also set these flags in mulle-gfx
//


// Define STBIDEF to use proper DLL export/import on Windows
#ifndef STBIDEF
# define STBIDEF MULLE__BITMAP_GLOBAL
#endif

#ifndef STBIWDEF
# define STBIWDEF MULLE__BITMAP_GLOBAL
#endif

#ifndef STBIRDEF
# define STBIRDEF MULLE__BITMAP_GLOBAL
#endif

// we don't want <math.h> here for now, so don't do those until i need them
#define STBI_NO_LINEAR
#define STBI_NO_HDR

// we don't need all image formats so turn off some
//#define STBI_NO_GIF
#define STBI_NO_TGA
#define STBI_NO_PSD
#define STBI_NO_PIC
#define STBI_NO_PNM

// #define STBI_NO_BMP   // have own BMP writer, but no reader

#ifdef __has_include
# if __has_include( <zlib.h>)
#  include <zlib.h>
#  define STBIW_ZLIB_COMPRESS compress_for_stbiw

static unsigned char  *compress_for_stbiw( unsigned char *data,
                                           int data_len,
                                           int *out_len,
                                           int quality)
{
   uLongf          bufSize = compressBound( data_len);
   unsigned char   *buf    = malloc( bufSize);

   if( buf == NULL)
      return( buf);

   if( compress2( buf, &bufSize, data, data_len, quality) != Z_OK)
   {
      free( buf);
      return( NULL);
   }
   *out_len = bufSize;
   return( buf);
}
# endif
#endif

#ifndef MULLE_BITMAP_NO_STB_IMAGE_IMPLEMENTATION
# define STB_IMAGE_IMPLEMENTATION
#endif
#include "stb_image.h"

#ifndef MULLE_BITMAP_NO_STB_IMAGE_WRITE_IMPLEMENTATION
# define STB_IMAGE_WRITE_IMPLEMENTATION
#endif
#include "stb_image_write.h"

#ifndef MULLE_BITMAP_NO_STB_IMAGE_RESIZE_IMPLEMENTATION
# define STB_IMAGE_RESIZE_IMPLEMENTATION
#endif
#include "stb_image_resize2.h"



static void   stb_image_allocator_free( void *block, struct mulle_allocator *allocator)
{
   stbi_image_free( block);
}


// the stb_image allocator is just there for freeing
MULLE__BITMAP_GLOBAL_VAR
struct mulle_allocator   mulle_stb_allocator =
{
   .calloc  = (void *(*)( size_t, size_t, struct mulle_allocator *)) abort,
   .reallocarray = (void *(*)( void *, size_t, size_t, struct mulle_allocator *)) abort,
   .free    = stb_image_allocator_free,
   .fail    = mulle_allocation_fail
};



void   CGBitmapInitWithContentsOfFile( struct CGBitmap *bitmap,
                                      char* filename)
{
   int                    width;
   int                    height;
   int                    channels;
   unsigned char          *bytes;
   struct CGBitmapInfo    bitmapInfo;

   if( ! bitmap)
      return;

   if( ! filename)
   {
      errno = EINVAL;
      goto fail;
   }

   bytes = stbi_load( filename, &width, &height, &channels, 4);
   if( ! bytes)
      goto fail;

   bitmapInfo = CGBitmapInfoMakeWH( width, height, 0, CGBitmapEncodingRGBABytes);
   CGBitmapInit( bitmap, bytes, bitmapInfo, &mulle_stb_allocator);
   return;

fail:
   memset( bitmap, 0, sizeof( *bitmap));
}


void   _CGBitmapInitWithFILE( struct CGBitmap *bitmap, FILE *fp)
{
   int                    width;
   int                    height;
   int                    channels;
   unsigned char          *bytes;
   struct CGBitmapInfo    bitmapInfo;

   bytes = stbi_load_from_file( fp, &width, &height, &channels, 4);
   if( bytes == NULL)
   {
      memset( bitmap, 0, sizeof( *bitmap));
      return;
   }

   bitmapInfo = CGBitmapInfoMakeWH( width, height, 0, CGBitmapEncodingRGBABytes);
   CGBitmapInit( bitmap, bytes, bitmapInfo, &mulle_stb_allocator);
}


void   CGBitmapInitWithFileBytes( struct CGBitmap *bitmap,
                                  void *filebytes,
                                  size_t length)
{
   int                    width;
   int                    height;
   int                    channels;
   unsigned char          *bytes;
   struct CGBitmapInfo    bitmapInfo;

   if( ! bitmap)
      return;

   if( ! filebytes || ! length)
   {
      errno = EINVAL;
      goto fail;
   }

   bytes = stbi_load_from_memory( filebytes, length, &width, &height, &channels, 4);
   if( bytes == NULL)
      goto fail;

   bitmapInfo = CGBitmapInfoMakeWH( width, height, 0, CGBitmapEncodingRGBABytes);
   CGBitmapInit( bitmap, bytes, bitmapInfo, &mulle_stb_allocator);
   return;

fail:
   memset( bitmap, 0, sizeof( *bitmap));
}



//
// stb_image_write expects tightly packed RGBA with straight alpha. Convert
// anything else (BGRA, ARGB, premultiplied alpha, flipped) to that canonical
// form first.
//
static int   CGBitmapPrepareCanonicalRGBA( struct CGBitmap bitmap,
                                           struct CGBitmap *canonical)
{
   struct CGBitmapInfo   info;

   if( bitmap.info.encoding == CGBitmapEncodingRGBABytes &&
       bitmap.info.stride == bitmap.info.size.width * 4)
   {
      *canonical = bitmap;
      return( 0);
   }

   info      = CGBitmapInfoMakeWHRGBABytes( bitmap.info.size.width,
                                             bitmap.info.size.height);
   *canonical = CGBitmapConvert( bitmap, info, NULL);
   return( CGBitmapIsNull( *canonical) ? -1 : 1);
}


// Write CGBitmap to PNG file. Returns 0 on success, -1 on failure.
int   CGBitmapWriteToPNGFile( struct CGBitmap bitmap, char *filename)
{
   struct CGBitmap   canonical;
   int               converted;
   int               rval;

   if( ! bitmap.bytes || ! filename)
   {
      errno = EINVAL;
      return( -1);
   }

   converted = CGBitmapPrepareCanonicalRGBA( bitmap, &canonical);
   if( converted < 0)
   {
      errno = EINVAL;
      return( -1);
   }

   rval = stbi_write_png( filename,
                          canonical.info.size.width,
                          canonical.info.size.height,
                          4,
                          canonical.bytes,
                          canonical.info.stride ? canonical.info.stride
                                                : canonical.info.size.width * 4);
   if( converted)
      CGBitmapDone( canonical);
   return( rval ? 0 : -1);
}


// Write CGBitmap to JPG file. quality 1-100. Returns 0 on success, -1 on failure.
int   CGBitmapWriteToJPGFile( struct CGBitmap bitmap, char *filename, int quality)
{
   struct CGBitmap   canonical;
   int               converted;
   int               rval;

   if( ! bitmap.bytes || ! filename)
   {
      errno = EINVAL;
      return( -1);
   }

   converted = CGBitmapPrepareCanonicalRGBA( bitmap, &canonical);
   if( converted < 0)
   {
      errno = EINVAL;
      return( -1);
   }

   rval = stbi_write_jpg( filename,
                          canonical.info.size.width,
                          canonical.info.size.height,
                          4,
                          canonical.bytes,
                          quality);
   if( converted)
      CGBitmapDone( canonical);
   return( rval ? 0 : -1);
}


#ifndef MULLE_BITMAP_NO_STB_IMAGE_RESIZE

static inline stbir_pixel_layout   CGBitmapEncodingGetSTBPixelLayout( CGBitmapEncoding encoding)
{
   switch( CGBitmapEncodingGetNumberOfColorComponents( encoding))
   {
   case 1 : return( STBIR_1CHANNEL);
   case 3 : return( STBIR_RGB);
   case 4 : return( STBIR_RGBA);
   default : return( (stbir_pixel_layout) -1);
   }
}


static inline stbir_datatype   CGBitmapEncodingGetSTBDatatype( CGBitmapEncoding encoding)
{
   if( CGBitmapEncodingIsFP( encoding))
      return( STBIR_TYPE_FLOAT);
   return( STBIR_TYPE_UINT8);
}


static inline int   CGBitmapEncodingIsSTBCompatible( CGBitmapEncoding encoding)
{
   return( CGBitmapEncodingIsRGBAOrder( encoding) &&
           ! CGBitmapEncodingIsPremultipliedAlpha( encoding));
}


int  _CGBitmapConvertSTB( struct CGBitmap dstImage, struct CGBitmap srcImage)
{
   STBIR_RESIZE   resize;

   //
   // STB has no notion of channel order or premultiplied alpha. Let the
   // generic converter handle those instead of silently scrambling channels.
   //
   if( ! CGBitmapEncodingIsSTBCompatible( srcImage.info.encoding) ||
       ! CGBitmapEncodingIsSTBCompatible( dstImage.info.encoding))
      return( 0);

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



#ifndef STBIR_MALLOC
# include <stdlib.h>
# define STBIR_MALLOC(size,user_data) ((void)(user_data), malloc(size))
# define STBIR_FREE(ptr,user_data)    ((void)(user_data), free(ptr))
#endif


static void   stbir_image_allocator_free( void *block, struct mulle_allocator *allocator)
{
   STBIR_FREE( block, 0);
}


// the stbi_image allocator is just there for freeing resized image data
MULLE__BITMAP_GLOBAL_VAR
struct mulle_allocator   mulle_stbir_allocator =
{
   .calloc  = (void *(*)( size_t, size_t, struct mulle_allocator *)) abort,
   .reallocarray = (void *(*)( void *, size_t, size_t, struct mulle_allocator *)) abort,
   .free    = stbir_image_allocator_free,
   .fail    = mulle_allocation_fail
};


