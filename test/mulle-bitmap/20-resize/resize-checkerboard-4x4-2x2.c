//
//  resize-checkerboard-4x4-2x2.c
//  mulle-bitmap
//
//  Downscales a 1-bit checkerboard 4x4 -> 2x2 through CGBitmapConvert.
//
//  This distinguishes which resampler actually produced the result:
//
//    - a filtering resampler (stb_image_resize2, which CGBitmapConvert claims
//      to use) averages each 2x2 source block. Every block of the checkerboard
//      holds two 0x00 and two 0xFF pixels, so every output pixel must be
//      mid-grey (0x7f/0x80).
//
//    - the nearest-neighbour fallback `_CGBitmapConvert` in CGBitmap.c samples
//      a single source pixel per destination pixel, so the output stays pure
//      0x00 / 0xFF and the checkerboard survives.
//
//  Mid-grey output means stb did the work. Saturated output means the stb
//  result was discarded and the fallback ran.
//
#include <mulle-bitmap/mulle-bitmap.h>


//
// 4x4 RGBA checkerboard, opaque. Each 2x2 block averages to 0x7f per channel.
//
#define B   { 0x00, 0x00, 0x00, 0xFF }
#define W   { 0xFF, 0xFF, 0xFF, 0xFF }

static unsigned char   rgba_pixels[ 4][ 4][ 4] =
{
   { B, W, B, W },
   { W, B, W, B },
   { B, W, B, W },
   { W, B, W, B }
};

#undef B
#undef W


int   main( int argc, char *argv[])
{
   struct CGBitmap   dstImage;
   struct CGBitmap   srcImage;
   unsigned char     *pixel;
   NSInteger         x;
   NSInteger         y;
   int               saturated;

   srcImage = CGBitmapMake( rgba_pixels,
                            CGBitmapInfoMakeWHRGBABytes( 4, 4),
                            NULL);

   dstImage = CGBitmapConvert( srcImage,
                               CGBitmapInfoMakeWHRGBABytes( 2, 2),
                               NULL);
   if( CGBitmapIsNull( dstImage))
   {
      mulle_printf( "CGBitmapConvert failed\n");
      return( 1);
   }

   saturated = 0;
   for( y = 0; y < 2; y++)
   {
      for( x = 0; x < 2; x++)
      {
         pixel = CGBitmapGetPixelBytes( dstImage, CGPixelPointMake( x, y));
         mulle_printf( "%ld,%ld: %02x%02x%02x%02x\n",
                       (long) x, (long) y,
                       pixel[ 0], pixel[ 1], pixel[ 2], pixel[ 3]);
         if( pixel[ 0] == 0x00 || pixel[ 0] == 0xFF)
            ++saturated;
      }
   }

   mulle_printf( "\nsaturated pixels : %d of 4\n", saturated);
   mulle_printf( "resampler        : %s\n",
                 saturated ? "nearest-neighbour fallback (stb result discarded)"
                           : "filtering (stb_image_resize2)");

   CGBitmapDone( dstImage);
   return( 0);
}
