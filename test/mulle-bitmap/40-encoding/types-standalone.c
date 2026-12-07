//
//  types-standalone.c
//  mulle-bitmap
//
//  Checks that CGBitmapTypes.h is usable without struct CGBitmap, and that
//  the encoding descriptor and integer rect math work on their own.
//
#include <mulle-bitmap/CGBitmapTypes.h>

#include <stdio.h>


int   main( int argc, char *argv[])
{
   struct CGPixelRect    r;
   struct CGBitmapInfo   info;
   CGBitmapEncoding      encoding;

   // geometry, all inline
   r = CGPixelRectMake( 2, 3, 10, 20);
   printf( "rect        : (%ld,%ld %ldx%ld)\n",
           (long) r.origin.x, (long) r.origin.y,
           (long) r.size.width, (long) r.size.height);

   // encoding descriptor, all inline
   encoding = CGBitmapEncodingRGBABytes;
   printf( "pixelSize   : %zu\n", CGBitmapEncodingGetPixelSize( encoding));
   printf( "components  : %d\n", CGBitmapEncodingGetNumberOfColorComponents( encoding));
   printf( "isFlipped   : %d\n", CGBitmapEncodingIsFlipped( encoding));
   printf( "flipped     : %d\n", CGBitmapEncodingIsFlipped( (CGBitmapEncoding)
                                    CGBitmapEncodingByFlipping( encoding)));

   // bitmap description without any pixels
   info = CGBitmapInfoMakeWH( 4, 3, 0, encoding);
   printf( "info stride : %ld\n", (long) info.stride);
   printf( "line 2 off  : %ld\n", (long) CGBitmapInfoGetLineByteOffset( info, 2));

   return( 0);
}
