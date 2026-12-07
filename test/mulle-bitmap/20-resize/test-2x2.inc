#include <mulle-bitmap/mulle-bitmap.h>
#include <mulle-buffer/mulle-buffer.h>

#include <stdio.h>


static unsigned char   rgba_pixels[ 2][ 2][ 4] =
{
   { { 0x61, 0x31, 0x01, 0xF1 }, { 0x02, 0x32, 0x62, 0xF1 } },
   { { 0x82, 0x92, 0xA2, 0xF2 }, { 0xA3, 0x93, 0x83, 0xF3 } }
};


static void   hexdump_image( struct CGBitmap *image)
{
   NSUInteger                    y;
   struct mulle_flushablebuffer  flushable_buffer;
   struct mulle_buffer           *buffer;
   char                          storage[ 1024];  // storage for buffer
   NSUInteger                    counter;

   // hex dump the Image
   mulle_flushablebuffer_init( &flushable_buffer,
                               storage,
                               sizeof( storage),
                               (mulle_flushablebuffer_flusher_t *) fwrite,
                               stdout);
   counter = 0;
   buffer  = mulle_flushablebuffer_as_buffer( &flushable_buffer);
   for( y = 0; y < image->info.size.height; y++)
   {
      mulle_buffer_hexdump( buffer,
                            _CGBitmapGetLineBytes( image, y),
                            _CGBitmapGetLineLength( image),
                            counter,
                            mulle_buffer_hexdump_default);
      counter += _CGBitmapGetLineLength( image);
   }
   mulle_flushablebuffer_done( &flushable_buffer);
}


static void  test( struct CGBitmapInfo dstInfo)
{
   struct CGBitmap   srcImage;
   struct CGBitmap   dstImage;

   srcImage = CGBitmapMake( rgba_pixels,
                            CGBitmapInfoMakeWHRGBABytes( 2, 2),
                            NULL);

   dstImage = CGBitmapConvert( srcImage, dstInfo, NULL);

   hexdump_image( &dstImage);
   CGBitmapDone( dstImage);
}
