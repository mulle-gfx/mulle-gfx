//
//  load-stride-rgb-bmp.c
//  mulle-bitmap
//
//  CGBitmapInitWithFileBytes (and its ...WithContentsOfFile / ...WithFILE
//  siblings) always ask stb for 4 channels:
//
//      bytes = stbi_load_from_memory( filebytes, length, &w, &h, &channels, 4);
//
//  so the returned buffer is unconditionally 4 bytes per pixel and the
//  encoding is set to CGBitmapEncodingRGBABytes. But the info is built with a
//  stride derived from the *file's* channel count:
//
//      CGBitmapInfoMakeWH( width, height, channels * width, ...RGBABytes)
//
//  `channels` is stb's out-parameter reporting what was found in the file, not
//  what was delivered. For any source that is not already 4-channel the stride
//  is too small, and every scanline past row 0 is addressed at the wrong
//  offset.
//
//  The input below is an embedded 4x3 24-bit (3 channel) top-down BMP whose
//  rows are solid red, solid green, solid blue. It is embedded rather than
//  generated because stbi_write_png is not linkable from outside the library
//  (only STBIDEF is remapped to MULLE__BITMAP_GLOBAL, STBIWDEF and STBIRDEF
//  are not, so the stb write/resize entry points are missing from the
//  import library).
//
#include <mulle-bitmap/mulle-bitmap.h>


#define WIDTH    4
#define HEIGHT   3

//
// 4x3, 24bpp, biHeight = -3 (top-down), BI_RGB, no row padding (4*3 == 12).
// Pixel order in a BMP is BGR.
//
static unsigned char   bmp_3channel[] =
{
   // -- BITMAPFILEHEADER (14 bytes)
   0x42, 0x4D,               // "BM"
   0x5A, 0x00, 0x00, 0x00,   // file size = 14 + 40 + 36 = 90
   0x00, 0x00, 0x00, 0x00,   // reserved
   0x36, 0x00, 0x00, 0x00,   // pixel data offset = 54

   // -- BITMAPINFOHEADER (40 bytes)
   0x28, 0x00, 0x00, 0x00,   // biSize = 40
   0x04, 0x00, 0x00, 0x00,   // biWidth = 4
   0xFD, 0xFF, 0xFF, 0xFF,   // biHeight = -3 -> top-down
   0x01, 0x00,               // biPlanes = 1
   0x18, 0x00,               // biBitCount = 24
   0x00, 0x00, 0x00, 0x00,   // biCompression = BI_RGB
   0x24, 0x00, 0x00, 0x00,   // biSizeImage = 36
   0x00, 0x00, 0x00, 0x00,   // biXPelsPerMeter
   0x00, 0x00, 0x00, 0x00,   // biYPelsPerMeter
   0x00, 0x00, 0x00, 0x00,   // biClrUsed
   0x00, 0x00, 0x00, 0x00,   // biClrImportant

   // -- pixel data, top-down, BGR
   0x00, 0x00, 0xFF,  0x00, 0x00, 0xFF,  0x00, 0x00, 0xFF,  0x00, 0x00, 0xFF, // red
   0x00, 0xFF, 0x00,  0x00, 0xFF, 0x00,  0x00, 0xFF, 0x00,  0x00, 0xFF, 0x00, // green
   0xFF, 0x00, 0x00,  0xFF, 0x00, 0x00,  0xFF, 0x00, 0x00,  0xFF, 0x00, 0x00  // blue
};


static char   *row_name( NSInteger y)
{
   switch( y)
   {
   case 0  : return( "red");
   case 1  : return( "green");
   default : return( "blue");
   }
}


int   main( int argc, char *argv[])
{
   CGBitmapEncoding   encoding;
   struct CGBitmap    bitmap;
   unsigned char      *pixel;
   NSInteger          expectedStride;
   NSInteger          stride;
   NSInteger          x;
   NSInteger          y;

   CGBitmapInitWithFileBytes( &bitmap, bmp_3channel, sizeof( bmp_3channel));
   if( CGBitmapIsNull( bitmap))
   {
      mulle_printf( "CGBitmapInitWithFileBytes failed\n");
      return( 1);
   }

   encoding       = CGBitmapGetEncoding( bitmap);
   stride         = CGBitmapGetStride( bitmap);
   expectedStride = WIDTH * (NSInteger) CGBitmapEncodingGetPixelSize( encoding);

   mulle_printf( "encoding        : %s\n", CGBitmapEncodingUTF8String( encoding));
   mulle_printf( "pixelSize       : %lu\n",
                 (unsigned long) CGBitmapEncodingGetPixelSize( encoding));
   mulle_printf( "size            : %ldx%ld\n",
                 (long) CGBitmapGetWidth( bitmap),
                 (long) CGBitmapGetHeight( bitmap));
   mulle_printf( "stride          : %ld\n", (long) stride);
   mulle_printf( "expected stride : %ld (width * pixelSize)\n",
                 (long) expectedStride);
   mulle_printf( "stride          : %s\n",
                 stride == expectedStride ? "ok" : "WRONG");

   //
   // Walk the rows through the public accessors. With a correct stride this
   // prints one solid red, one solid green and one solid blue row.
   //
   mulle_printf( "\nrows as addressed via CGBitmapGetPixelBytes:\n");
   for( y = 0; y < HEIGHT; y++)
   {
      mulle_printf( "   row %ld (want %-5s):", (long) y, row_name( y));
      for( x = 0; x < WIDTH; x++)
      {
         pixel = CGBitmapGetPixelBytes( bitmap, CGPixelPointMake( x, y));
         mulle_printf( " %02x%02x%02x%02x",
                       pixel[ 0], pixel[ 1], pixel[ 2], pixel[ 3]);
      }
      mulle_printf( "\n");
   }

   CGBitmapDone( bitmap);
   return( 0);
}
