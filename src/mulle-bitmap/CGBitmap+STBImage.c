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

#ifndef NO_STB_IMAGE_IMPLEMENTATION
# define STB_IMAGE_IMPLEMENTATION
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
#include <stb_image.h>


static void   stb_image_allocator_free( void *block, struct mulle_allocator *allocator)
{
   stbi_image_free( block);
}


// the stb_image allocator is just there for freeing
struct mulle_allocator   mulle_stb_allocator =
{
   .calloc  = (void *(*)( size_t, size_t, struct mulle_allocator *)) abort,
   .realloc = (void *(*)( void *, size_t, struct mulle_allocator *)) abort,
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

   bitmapInfo = CGBitmapInfoMakeWH( width, height, channels * width, CGBitmapEncodingRGBABytes);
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

   bitmapInfo = CGBitmapInfoMakeWH( width, height, channels * width, CGBitmapEncodingRGBABytes);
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

   bitmapInfo = CGBitmapInfoMakeWH( width, height, channels * width, CGBitmapEncodingRGBABytes);
   CGBitmapInit( bitmap, bytes, bitmapInfo, &mulle_stb_allocator);
   return;

fail:
   memset( bitmap, 0, sizeof( *bitmap));
}
