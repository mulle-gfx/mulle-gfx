#ifndef cg_bitmap_bmp_h__
#define cg_bitmap_bmp_h__

#include "CGBitmap.h"

#include <errno.h>
#include <stdio.h>


//
// Low level debug code, not to be placed in MulleUIImage
// (Maybe own library)
// TODO:
int   bmp_rgba32_write_file( char *filename,
                             void *image,                // rgba image bytes
                             unsigned int width,         // in pixels
                             unsigned int height,        // in pixels
                             int stridebytes);           // usually width * 4


int   bmp_grayscale_write_file( char *filename,
                                void *image,         // grayscale image bytes
                                unsigned int width,  // in pixels
                                unsigned int height, // in pixels
                                int stridebytes);    // usually same as width

// used for tests who write to stdout
int   bmpfile_write_rgba32_header( FILE *fp,
                                   unsigned int width,
                                   unsigned int height);

int   bmpfile_write_rgba32_bitmap( FILE *fp,
                                   void *bitmap,
                                   unsigned int width,
                                   unsigned int height,
                                   int stridebytes);
int   bmpfile_write_grayscale_bitmap( FILE *fp,
                                      void *bitmap,
                                      unsigned int width,
                                      unsigned int height,
                                      int stridebytes);


int    CGBitmapWriteToBMPFile( struct CGBitmap bitmap,
                               char *filename);

//
// dumps to ./bitmap-0000.bmp
//
int   CGBitmapDump( struct CGBitmap bitmap);        // in pixels
                             

#endif
