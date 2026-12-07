#include "test-2x2.inc"


int   main( int argc, char *argv[])
{
   struct CGBitmapInfo           dstImageInfo;

   dstImageInfo = CGBitmapInfoMake( CGPixelSizeMake( 2, 2), 0, CGBitmapEncodingMonochromeBytes);
   test( dstImageInfo);

   return( 0);
}
