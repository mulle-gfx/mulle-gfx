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

#endif


// not necessarily the same as mulle_stbi_allocator
MULLE__BITMAP_EXTERN_GLOBAL
struct mulle_allocator   mulle_stb_allocator;
