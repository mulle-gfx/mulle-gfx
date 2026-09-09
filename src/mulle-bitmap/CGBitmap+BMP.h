//
//  CGBitmap+BMP.h
//  mulle-bitmap
//
//  Copyright (c) 2025 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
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
// dumps to ./dump-NNNN.bmp
//
MULLE__BITMAP_GLOBAL
int   CGBitmapDump( struct CGBitmap bitmap);        // in pixels
                             

#endif
