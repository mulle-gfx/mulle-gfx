//
//  png-channel-order.c
//  mulle-bitmap
//
//  The PNG writer accepts any CGBitmap encoding and canonicalizes to straight
//  RGBA before handing the data to stb_image_write.
//
#include <mulle-bitmap/mulle-bitmap.h>

#include <stdio.h>


static unsigned char   source_bytes[ 4] = { 0x10, 0x20, 0x30, 0xff };


static void   dump( char *name, struct CGBitmap bitmap)
{
   unsigned char   *p;

   p = CGBitmapGetBytes( bitmap);
   mulle_printf( "%-12s %02x %02x %02x %02x\n",
                 name, p[ 0], p[ 1], p[ 2], p[ 3]);
}


int   main( int argc, char *argv[])
{
   struct CGBitmap       loaded;
   struct CGBitmap       source;
   struct CGBitmap       bgra;
   struct CGBitmapInfo   info;

   source = CGBitmapMake( source_bytes,
                          CGBitmapInfoMakeWHRGBABytes( 1, 1),
                          NULL);
   info   = CGBitmapInfoMake( CGPixelSizeMake( 1, 1), 0,
                              CGBitmapEncodingBGRABytes);
   bgra   = CGBitmapConvert( source, info, NULL);

   dump( "BGRA", bgra);
   mulle_printf( "write=%d\n",
                 CGBitmapWriteToPNGFile( bgra, "channel-order.png") == 0);

   CGBitmapInitWithContentsOfFile( &loaded, "channel-order.png");
   dump( "PNG RGBA", loaded);

   CGBitmapDone( bgra);
   CGBitmapDone( loaded);
   remove( "channel-order.png");
   return( 0);
}
