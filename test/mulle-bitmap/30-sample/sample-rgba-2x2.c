#include <mulle-bitmap/mulle-bitmap.h>

#include <stdio.h>
#include <math.h>


static unsigned char   rgba_pixels[ 2][ 2][ 4] =
{
   { { 0xFF, 0x00, 0x00, 0xFF }, { 0xFF, 0xFF, 0x00, 0xFF } },
   { { 0x00, 0x00, 0xFF, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF } }
};


int   main( int argc, char *argv[])
{
   struct CGBitmap   bitmap;
   float             x, y;
   float             rgba[ 4];

   bitmap = CGBitmapMake( rgba_pixels,
                          CGBitmapInfoMakeWHRGBABytes( 2, 2),
                          NULL);

   for( y = -1.5f; y < 2.6f; y += 0.25f)
   {
      for( x = -1.5f; x < 2.6f; x += 0.25f)
      {
         CGBitmapColorAverage1x1AtPoint( bitmap, x, y, rgba);
         mulle_printf( "%.2f,%.2f: %02x%02x%02x%02x\n",
                     x, y,
                     (unsigned int) roundf( rgba[ 0] * 255.0),
                     (unsigned int) roundf( rgba[ 1] * 255.0),
                     (unsigned int) roundf( rgba[ 2] * 255.0),
                     (unsigned int) roundf( rgba[ 3] * 255.0));

      }
      mulle_printf( "\n");
   }

   CGBitmapDone( bitmap);
   return( 0);
}
