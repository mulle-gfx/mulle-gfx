#ifndef cg_bitmap_bmp_h__
#define cg_bitmap_bmp_h__

#include "CGBitmap.h"

#include <errno.h>
#include <stdio.h>


//
// Low level debug code, not to be placed in MulleUIImage
// (Maybe own library)
// TODO:
MULLE__BITMAP_GLOBAL
int   bmp_rgba32_write_file( char *filename,
                             void *image,                // rgba image bytes
                             unsigned int width,         // in pixels
                             unsigned int height,        // in pixels
                             int stridebytes);           // usually width * 4


MULLE__BITMAP_GLOBAL
int   bmp_grayscale_write_file( char *filename,
                                void *image,         // grayscale image bytes
                                unsigned int width,  // in pixels
                                unsigned int height, // in pixels
                                int stridebytes);    // usually same as width

// used for tests who write to stdout
MULLE__BITMAP_GLOBAL
int   bmpfile_write_rgba32_header( FILE *fp,
                                   unsigned int width,
                                   unsigned int height);

MULLE__BITMAP_GLOBAL
int   bmpfile_write_rgba32_bitmap( FILE *fp,
                                   void *bitmap,
                                   unsigned int width,
                                   unsigned int height,
                                   int stridebytes);
MULLE__BITMAP_GLOBAL
int   bmpfile_write_grayscale_bitmap( FILE *fp,
                                      void *bitmap,
                                      unsigned int width,
                                      unsigned int height,
                                      int stridebytes);


MULLE__BITMAP_GLOBAL
int    CGBitmapWriteToBMPFile( struct CGBitmap bitmap,
                               char *filename);

//
// dumps to ./bitmap-0000.bmp
//
MULLE__BITMAP_GLOBAL
int   CGBitmapDump( struct CGBitmap bitmap);        // in pixels
                             

#endif
