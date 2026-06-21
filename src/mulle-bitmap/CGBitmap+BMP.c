#include "CGBitmap+BMP.h"

#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
static inline int putc_unlocked( int c, FILE *fp)
{
   return( putc( c, fp));
}
#endif

//
// stolen from https://stackoverflow.com/questions/2654480/writing-bmp-image-in-pure-c-c-without-other-libraries#2654860
// and pretty much completely rewritten
// Note: removed padding code, since we are dumping 32 bits anyway
//

typedef unsigned char   bmp_fileheader_t[ 14];
typedef unsigned char   bmp_infoheader_t[ 40];

#define BMP_BYTESPERPIXEL   4  // this is more for readability than for change


static void   bmp_init_fileheader( bmp_fileheader_t fileheader,
                                   unsigned int width,
                                   unsigned int height)
{
   unsigned int  size;

   size = sizeof( bmp_fileheader_t) + sizeof( bmp_infoheader_t) + (width * BMP_BYTESPERPIXEL) * height;

   memset( fileheader, 0, sizeof( bmp_fileheader_t));

   fileheader[0]  = (unsigned char) ('B');
   fileheader[1]  = (unsigned char) ('M');
   fileheader[2]  = (unsigned char) (size);
   fileheader[3]  = (unsigned char) (size >> 8);
   fileheader[4]  = (unsigned char) (size >> 16);
   fileheader[5]  = (unsigned char) (size >> 24);
   fileheader[10] = (unsigned char) (sizeof( bmp_fileheader_t) + sizeof( bmp_infoheader_t));
}


static void   bmp_init_infoheader( bmp_infoheader_t infoheader,
                                   unsigned int width,
                                   unsigned int height)
{
   memset( infoheader, 0, sizeof( bmp_infoheader_t));

   infoheader[0]  = (unsigned char) (sizeof( bmp_infoheader_t));
   infoheader[4]  = (unsigned char) (width);
   infoheader[5]  = (unsigned char) (width >> 8);
   infoheader[6]  = (unsigned char) (width >> 16);
   infoheader[7]  = (unsigned char) (width >> 24);
   // negative height means top to bottom as should be the law
   infoheader[8]  = (unsigned char) (-height);
   infoheader[9]  = (unsigned char) (-height >> 8);
   infoheader[10] = (unsigned char) (-height >> 16);
   infoheader[11] = (unsigned char) (-height >> 24);
   infoheader[12] = (unsigned char) (1);
   infoheader[14] = (unsigned char) (BMP_BYTESPERPIXEL * 8);
}


int   bmpfile_write_rgba32_header( FILE *fp,
                                   unsigned int width,
                                   unsigned int height)
{
   bmp_fileheader_t   fileheader;
   bmp_infoheader_t   infoheader;
   size_t             written;

   bmp_init_fileheader( fileheader, width, height);
   bmp_init_infoheader( infoheader, width, height);

   written  = fwrite( fileheader, 1, sizeof( bmp_fileheader_t), fp);
   written += fwrite( infoheader, 1, sizeof( bmp_infoheader_t), fp);
   if( written != sizeof( bmp_fileheader_t) + sizeof( bmp_infoheader_t))
   {
      fclose( fp);
      return( -1);
   }
   return( 0);
}


int   bmpfile_write_rgba32_bitmap( FILE *fp,
                                   void *bitmap,
                                   unsigned int width,
                                   unsigned int height,
                                   int stridebytes)
{
   size_t          written;
   size_t          expected;
   unsigned char   *image;
   unsigned int    i;
   unsigned int    j;
   unsigned char   *p;

   image     = bitmap;
   written   = 0;
   for( i = 0; i < height; i++)
   {
      p = image;
      for( j = 0; j < width; j++)
      {
         written += putc_unlocked( p[ 2], fp) != EOF;  // blue
         written += putc_unlocked( p[ 1], fp) != EOF;  // green
         written += putc_unlocked( p[ 0], fp) != EOF;  // red
         written += putc_unlocked( p[ 3], fp) != EOF;  // alpha
         p += 4;
      }

      image += stridebytes;
   }

   expected = (BMP_BYTESPERPIXEL * width) * height;
   return( written == expected ? 0 : -1);
}


int   bmp_rgba32_write_file( char *filename,
                             void *image,
                             unsigned int width,
                             unsigned int height,
                             int stridebytes)
{
   FILE   *fp;
   int    rval;

   if( ! stridebytes)
      stridebytes = width * 4;

   fp = fopen( filename, "wb");
   if( ! fp)
      return( -1);

   rval  = bmpfile_write_rgba32_header( fp, width, height);
   rval |= bmpfile_write_rgba32_bitmap( fp, image, width, height, stridebytes);
   fclose( fp);

   return( rval);
}


int   bmpfile_write_grayscale_bitmap( FILE *fp,
                                      void *bitmap,
                                      unsigned int width,
                                      unsigned int height,
                                      int stridebytes)
{
   size_t          written;
   size_t          expected;
   unsigned char   *image;
   unsigned int    i;
   unsigned int    j;
   float           mono;

   image    = bitmap;
   written  = 0;
   expected = height * width * 4;
   for( i = 0; i < height; i++)
   {
      for( j = 0; j < width; j++)
      {
         mono     = *image++ / 255.0f;
         written += putc_unlocked( (unsigned char) (0.0721f * mono * 0xFF), fp) != EOF;  // blue
         written += putc_unlocked( (unsigned char) (0.7154f * mono * 0xFF), fp) != EOF;  // green
         written += putc_unlocked( (unsigned char) (0.2125f * mono * 0xFF), fp) != EOF;  // red
         written += putc_unlocked( 0xFF, fp) != EOF;    				 // alpha
      }

      image += stridebytes - width;
   }
   return( written == expected ? 0 : -1);
}


int   bmp_grayscale_write_file( char *filename,
                                void *image,         // grayscale image bytes
                                unsigned int width,  // in pixels
                                unsigned int height, // in pixels
                                int stridebytes)    // usually same as width
{
   FILE   *fp;
   int    rval;

   if( ! stridebytes)
      stridebytes = width;

   fp = fopen( filename, "wb");
   if( ! fp)
      return( -1);

   rval  = bmpfile_write_rgba32_header( fp, width, height);
   rval |= bmpfile_write_grayscale_bitmap( fp, image, width, height, stridebytes);
   fclose( fp);

   return( rval);
}


int   CGBitmapWriteToBMPFile( struct CGBitmap bitmap,
                              char *filename)
{
   if( ! bitmap.bytes)
   {
      errno = EINVAL;
      return( -1);
   }

   if( CGBitmapHasRGBABytesEncoding( bitmap))
   {
      return( bmp_rgba32_write_file( filename,
                                     bitmap.bytes,
                                     bitmap.info.size.width,
                                     bitmap.info.size.height,
                                     bitmap.info.stride));
   }

   if( CGBitmapHasMonochromeByteEncoding( bitmap))
   {
      return( bmp_grayscale_write_file( filename,
                                        bitmap.bytes,
                                        bitmap.info.size.width,
                                        bitmap.info.size.height,
                                        bitmap.info.stride));
   }
   errno = EINVAL;
   return( -1);
}



// force symbol to stay ?
int   CGBitmapDump( struct CGBitmap bitmap)        // in pixels
{
   static int   nr;
   int          rval;

   mulle_buffer_do( buffer)
   {
      mulle_buffer_sprintf( buffer, "dump-%04x.bmp", nr++ % 10000);
      rval = CGBitmapWriteToBMPFile( bitmap, mulle_buffer_get_string( buffer));
   }
   return( rval);
}                       

