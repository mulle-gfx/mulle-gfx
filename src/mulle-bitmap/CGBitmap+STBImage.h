//
//  CGBitmap+STBImage.h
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
#ifndef cg_bitmap_stb_image_h__
#define cg_bitmap_stb_image_h__

#include "CGBitmap.h"


MULLE__BITMAP_GLOBAL
void   CGBitmapInitWithContentsOfFile( struct CGBitmap *bitmap,
                                       char* filename);

MULLE__BITMAP_GLOBAL
void   _CGBitmapInitWithFILE( struct CGBitmap *bitmap,
                              FILE *fp);

MULLE__BITMAP_GLOBAL
void   CGBitmapInitWithFileBytes( struct CGBitmap *bitmap,
                                  void *bytes,
                                  size_t length);

// Write CGBitmap to PNG file. Returns 0 on success, -1 on failure.
MULLE__BITMAP_GLOBAL
int   CGBitmapWriteToPNGFile( struct CGBitmap bitmap, char *filename);

MULLE__BITMAP_GLOBAL
int   CGBitmapWriteToJPGFile( struct CGBitmap bitmap, char *filename, int quality);

MULLE__BITMAP_GLOBAL
int  _CGBitmapConvertSTB( struct CGBitmap dstImage, struct CGBitmap srcImage);

// not necessarily the same as mulle_stbi_allocator
// (MULLE__BITMAP_GLOBAL already provides `extern`)
MULLE__BITMAP_GLOBAL
struct mulle_allocator   mulle_stb_allocator;

// the allocator handed to stb_image_resize2
MULLE__BITMAP_GLOBAL
struct mulle_allocator   mulle_stbir_allocator;

#endif
