//
//  get-rgba-bytes.c
//  mulle-bitmap
//
//  Characterizes CGBitmapGetRGBABytes: batch readback of an arbitrary
//  encoding into straight-alpha, row-major RGBA bytes.
//
//  The source is a 2x2 BGRA premultiplied bitmap:
//
//    (0,0) 00 00 00 00   transparent
//    (1,0) 40 20 10 80   premultiplied
//    (0,1) 80 40 20 80
//    (1,1) ff ff ff ff
//
#include <mulle-bitmap/mulle-bitmap.h>

#include <stdio.h>
#include <string.h>


static unsigned char   source_bytes[ 16] =
{
   0x00, 0x00, 0x00, 0x00,
   0x40, 0x20, 0x10, 0x80,
   0x80, 0x40, 0x20, 0x80,
   0xff, 0xff, 0xff, 0xff
};


static char   *dump( unsigned char *bytes, unsigned int length)
{
   static char   buf[ 4 * 16 * 3 + 1];
   unsigned int  i;

   buf[ 0] = 0;
   for( i = 0; i < length; i++)
      sprintf( &buf[ strlen( buf)],
               (i ? " %02x" : "%02x"), bytes[ i]);
   return( buf);
}


int   main( int argc, char *argv[])
{
   struct CGBitmap       bitmap;
   struct CGBitmapInfo   info;
   unsigned char         bytes[ 16];
   char                  *expected;
   int                   rval;
   int                   ok;

   info   = CGBitmapInfoMake( CGPixelSizeMake( 2, 2), 0,
                              CGBitmapEncodingBGRAPremultipliedBytes);
   bitmap = CGBitmapMake( source_bytes, info, NULL);

   memset( bytes, 0xEE, sizeof( bytes));
   rval = CGBitmapGetRGBABytes( bitmap,
                                CGPixelRectMake( 0, 0, 2, 2),
                                bytes,
                                0);
   expected = "00 00 00 00 20 40 80 80 40 80 ff 80 ff ff ff ff";
   ok       = rval == 1 && ! strcmp( dump( bytes, 16), expected);
   mulle_printf( "full rval=%d %s %s\n", rval, dump( bytes, 16),
                 ok ? "ok" : "WRONG");

   memset( bytes, 0xEE, sizeof( bytes));
   rval     = CGBitmapGetRGBABytes( bitmap,
                                    CGPixelRectMake( 1, 0, 2, 1),
                                    bytes,
                                    0);
   expected = "20 40 80 80";
   ok       = rval == 1 && ! strcmp( dump( bytes, 4), expected);
   mulle_printf( "clip-right rval=%d %s %s\n", rval, dump( bytes, 4),
                 ok ? "ok" : "WRONG");

   memset( bytes, 0xEE, sizeof( bytes));
   rval = CGBitmapGetRGBABytes( bitmap,
                                CGPixelRectMake( 3, 0, 1, 1),
                                bytes,
                                0);
   ok   = rval == 0;
   mulle_printf( "out-of-bounds rval=%d %s\n", rval, ok ? "ok" : "WRONG");

   return( 0);
}
