//
//  channel-order.c
//  mulle-bitmap
//
//  Verifies channel order and premultiplied alpha in CGBitmapEncoding.
//  The source pixel is straight-alpha RGBA: 0x80, 0x40, 0x20, 0x80.
//
#include <mulle-bitmap/mulle-bitmap.h>


struct testcase
{
   char               *name;
   CGBitmapEncoding   encoding;
};


static unsigned char   source_bytes[ 4] = { 0x80, 0x40, 0x20, 0x80 };


static void   dump( char *name, struct CGBitmap bitmap)
{
   unsigned char   *p;

   p = CGBitmapGetBytes( bitmap);
   mulle_printf( "%-26s %02x %02x %02x %02x\n",
                 name, p[ 0], p[ 1], p[ 2], p[ 3]);
}


int   main( int argc, char *argv[])
{
   struct testcase       *p;
   struct testcase       *sentinel;
   struct testcase        testcases[] =
   {
      { "BGRABytes",                 CGBitmapEncodingBGRABytes },
      { "ARGBBytes",                 CGBitmapEncodingARGBBytes },
      { "ABGRBytes",                 CGBitmapEncodingABGRBytes },
      { "RGBAPremultipliedBytes",    CGBitmapEncodingRGBAPremultipliedBytes },
      { "BGRAPremultipliedBytes",    CGBitmapEncodingBGRAPremultipliedBytes },
      { "ARGBPremultipliedBytes",    CGBitmapEncodingARGBPremultipliedBytes },
      { "ABGRPremultipliedBytes",    CGBitmapEncodingABGRPremultipliedBytes }
   };
   struct CGBitmap        converted;
   struct CGBitmap        roundtrip;
   struct CGBitmap        source;
   struct CGBitmapInfo    info;
   CGBitmapEncoding       encoding;
   float                  rgba[ 4];
   int                    ok;

   source = CGBitmapMake( source_bytes,
                          CGBitmapInfoMakeWHRGBABytes( 1, 1),
                          NULL);
   dump( "source RGBA", source);

   p        = testcases;
   sentinel = &p[ sizeof( testcases) / sizeof( testcases[ 0])];
   while( p < sentinel)
   {
      info      = CGBitmapInfoMake( CGPixelSizeMake( 1, 1), 0, p->encoding);
      converted = CGBitmapConvert( source, info, NULL);
      dump( p->name, converted);
      CGBitmapDone( converted);
      ++p;
   }

   info      = CGBitmapInfoMake( CGPixelSizeMake( 1, 1), 0,
                                 CGBitmapEncodingRGBAPremultipliedBytes);
   converted = CGBitmapConvert( source, info, NULL);
   info      = CGBitmapInfoMakeWHRGBABytes( 1, 1);
   roundtrip = CGBitmapConvert( converted, info, NULL);
   dump( "roundtrip premultiplied", roundtrip);
   CGBitmapDone( converted);
   CGBitmapDone( roundtrip);

   info      = CGBitmapInfoMake( CGPixelSizeMake( 1, 1), 0,
                                 CGBitmapEncodingBGRABytes);
   converted = CGBitmapConvert( source, info, NULL);
   info      = CGBitmapInfoMakeWHRGBABytes( 1, 1);
   roundtrip = CGBitmapConvert( converted, info, NULL);
   dump( "roundtrip BGRA", roundtrip);
   CGBitmapDone( converted);
   CGBitmapDone( roundtrip);

   encoding = CGBitmapEncodingBGRABytes;
   mulle_printf( "BGRA order=%d premul=%d\n",
                 CGBitmapEncodingGetChannelOrder( encoding),
                 CGBitmapEncodingIsPremultipliedAlpha( encoding));

   encoding = CGBitmapEncodingBGRAPremultipliedBytes;
   mulle_printf( "BGRA premul order=%d premul=%d\n",
                 CGBitmapEncodingGetChannelOrder( encoding),
                 CGBitmapEncodingIsPremultipliedAlpha( encoding));

   encoding = (CGBitmapEncoding) CGBitmapEncodingByFlipping( CGBitmapEncodingBGRABytes);
   mulle_printf( "flipped BGRA order=%d flipped=%d premul=%d\n",
                 CGBitmapEncodingGetChannelOrder( encoding),
                 CGBitmapEncodingIsFlipped( encoding),
                 CGBitmapEncodingIsPremultipliedAlpha( encoding));

   info      = CGBitmapInfoMake( CGPixelSizeMake( 1, 1), 0,
                                 CGBitmapEncodingRGBAPremultipliedBytes);
   converted = CGBitmapConvert( source, info, NULL);
   ok        = _CGBitmapGetPixelRGBAFloatComponents( &converted,
                                                     CGPixelPointMake( 0, 0),
                                                     rgba);
   mulle_printf( "read premul ok=%d rgba=%.2f %.2f %.2f %.2f\n",
                 ok, rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]);
   CGBitmapDone( converted);
   return( 0);
}
