//
//  recode-mono-to-rgba.c
//  mulle-bitmap
//
//  Converts a monochrome byte bitmap to RGBA bytes.
//
//  Reading a monochrome pixel has exactly one sensible meaning: the single
//  stored value is the intensity, so it expands to R == G == B == value with
//  opaque alpha. Grey stays grey.
//
//  `MonochromeByteRead` in CGBitmap.c instead applies the *forward* luminance
//  weights on the way in:
//
//      mono     = *p++ / 255.0f;
//      rgba[ 0] = 0.2125f * mono;
//      rgba[ 1] = 0.7154f * mono;
//      rgba[ 2] = 0.0721f * mono;
//
//  Those coefficients belong in the RGB -> grey direction (and are correctly
//  used that way in `MonochromeByteWrite`). Applying them again on read tints
//  every grey towards green and darkens it, so a mono ramp does not come back
//  as a neutral grey ramp.
//
//  Any "WRONG" marker below is a defect.
//
#include <mulle-bitmap/mulle-bitmap.h>


#define WIDTH    5
#define HEIGHT   1

//
// a neutral grey ramp: black, quarter, mid, three quarter, white
//
static unsigned char   mono_pixels[ HEIGHT][ WIDTH] =
{
   { 0x00, 0x40, 0x80, 0xC0, 0xFF }
};


int   main( int argc, char *argv[])
{
   struct CGBitmap   dstImage;
   struct CGBitmap   srcImage;
   unsigned char     *pixel;
   NSInteger         x;
   int               neutral;

   srcImage = CGBitmapMake( mono_pixels,
                            CGBitmapInfoMake( CGPixelSizeMake( WIDTH, HEIGHT),
                                              0,
                                              CGBitmapEncodingMonochromeBytes),
                            NULL);
   if( CGBitmapIsNull( srcImage))
   {
      mulle_printf( "CGBitmapMake failed\n");
      return( 1);
   }

   dstImage = CGBitmapConvert( srcImage,
                               CGBitmapInfoMakeWHRGBABytes( WIDTH, HEIGHT),
                               NULL);
   if( CGBitmapIsNull( dstImage))
   {
      mulle_printf( "CGBitmapConvert failed\n");
      return( 1);
   }

   mulle_printf( "%-6s %-10s %-6s\n", "mono", "rgba", "neutral (r==g==b)");
   for( x = 0; x < WIDTH; x++)
   {
      pixel   = CGBitmapGetPixelBytes( dstImage, CGPixelPointMake( x, 0));
      neutral = (pixel[ 0] == pixel[ 1]) && (pixel[ 1] == pixel[ 2]);

      mulle_printf( "  %02x   %02x%02x%02x%02x   %s\n",
                    mono_pixels[ 0][ x],
                    pixel[ 0], pixel[ 1], pixel[ 2], pixel[ 3],
                    neutral ? "ok" : "WRONG");
   }

   CGBitmapDone( dstImage);
   return( 0);
}
