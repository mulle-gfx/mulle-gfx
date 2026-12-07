//
//  encoding-fields.c
//  mulle-bitmap
//
//  Characterizes the CGBitmapEncoding packed bitfield accessors against the
//  layout documented in CGBitmap.h:
//
//     | pppppp | xaccffffobbbtnnn | ssssssss |
//
//  For every defined encoding this prints the decoded fields and checks them
//  against the values implied by the encoding's name. A "WRONG" marker means
//  an accessor disagrees with the name, which is a defect.
//
//  Channel order and premultiplied alpha are exercised by channel-order.c.
//
#include <mulle-bitmap/mulle-bitmap.h>


struct expectation
{
   char               *name;
   CGBitmapEncoding   encoding;
   int                components;   // 1 mono, 3 rgb, 4 rgba
   int                componentSize;// 1 byte, 4 float
   int                isFP;
   int                isFlipped;
};


static struct expectation   expectations[] =
{
   { "RGBABytes",             CGBitmapEncodingRGBABytes,             4, 1, 0, 0 },
   { "FlipYRGBABytes",        CGBitmapEncodingFlipYRGBABytes,        4, 1, 0, 1 },
   { "RGBAFloats",            CGBitmapEncodingRGBAFloats,            4, 4, 1, 0 },
   { "FlipYRGBAFloats",       CGBitmapEncodingFlipYRGBAFloats,       4, 4, 1, 1 },
   { "MonochromeBytes",       CGBitmapEncodingMonochromeBytes,       1, 1, 0, 0 },
   { "FlipYMonochromeBytes",  CGBitmapEncodingFlipYMonochromeBytes,  1, 1, 0, 1 },
   { "MonochromeFloats",      CGBitmapEncodingMonochromeFloats,      1, 4, 1, 0 },
   { "FlipYMonochromeFloats", CGBitmapEncodingFlipYMonochromeFloats, 1, 4, 1, 1 },
   { "RGBBytes",              CGBitmapEncodingRGBBytes,              3, 1, 0, 0 },
   { "FlipYRGBBytes",         CGBitmapEncodingFlipYRGBBytes,         3, 1, 0, 1 },
   { "RGBFloats",             CGBitmapEncodingRGBFloats,             3, 4, 1, 0 },
   { "FlipYRGBFloats",        CGBitmapEncodingFlipYRGBFloats,        3, 4, 1, 1 }
};


static char   *ok_or_wrong( int actual, int expected)
{
   return( actual == expected ? "ok" : "WRONG");
}


int   main( int argc, char *argv[])
{
   CGBitmapEncoding      encoding;
   CGBitmapEncoding      flipped;
   struct expectation    *p;
   struct expectation    *sentinel;
   int                   components;
   int                   fp;
   int                   flipping;
   size_t                componentSize;
   size_t                pixelSize;

   p        = expectations;
   sentinel = &p[ sizeof( expectations) / sizeof( expectations[ 0])];

   while( p < sentinel)
   {
      encoding      = p->encoding;
      components    = CGBitmapEncodingGetNumberOfColorComponents( encoding);
      componentSize = CGBitmapEncodingGetSizeOfComponent( encoding);
      pixelSize     = CGBitmapEncodingGetPixelSize( encoding);
      fp            = CGBitmapEncodingIsFP( encoding);
      flipping      = CGBitmapEncodingIsFlipped( encoding);

      mulle_printf( "%-22s 0x%04lx\n", p->name, (unsigned long) encoding);
      mulle_printf( "   components    : %d (%s)\n",
                    components, ok_or_wrong( components, p->components));
      mulle_printf( "   componentSize : %lu (%s)\n",
                    (unsigned long) componentSize,
                    ok_or_wrong( (int) componentSize, p->componentSize));
      mulle_printf( "   pixelSize     : %lu (%s)\n",
                    (unsigned long) pixelSize,
                    ok_or_wrong( (int) pixelSize,
                                 p->components * p->componentSize));
      mulle_printf( "   isFP          : %d (%s)\n",
                    fp, ok_or_wrong( fp, p->isFP));
      mulle_printf( "   isFlipped     : %d (%s)\n",
                    flipping, ok_or_wrong( flipping, p->isFlipped));

      // flipping must be an involution and must not disturb any other field
      flipped = (CGBitmapEncoding) CGBitmapEncodingByFlipping( encoding);
      mulle_printf( "   flip          : 0x%04lx isFlipped=%d (%s)\n",
                    (unsigned long) flipped,
                    CGBitmapEncodingIsFlipped( flipped),
                    ok_or_wrong( CGBitmapEncodingIsFlipped( flipped),
                                 ! p->isFlipped));
      mulle_printf( "   flip flip     : 0x%04lx (%s)\n",
                    (unsigned long) (CGBitmapEncoding) CGBitmapEncodingByFlipping( flipped),
                    ok_or_wrong( (CGBitmapEncoding) CGBitmapEncodingByFlipping( flipped) == encoding, 1));
      mulle_printf( "   unflip        : 0x%04lx isFlipped=%d (%s)\n",
                    (unsigned long) (CGBitmapEncoding) CGBitmapEncodingByRemovingFlipping( encoding),
                    CGBitmapEncodingIsFlipped( (CGBitmapEncoding) CGBitmapEncodingByRemovingFlipping( encoding)),
                    ok_or_wrong( CGBitmapEncodingIsFlipped( (CGBitmapEncoding) CGBitmapEncodingByRemovingFlipping( encoding)), 0));
      mulle_printf( "   name          : %s\n",
                    CGBitmapEncodingUTF8String( encoding));
      mulle_printf( "\n");

      ++p;
   }

   return( 0);
}
