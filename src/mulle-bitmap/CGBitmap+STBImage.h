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
MULLE__BITMAP_GLOBAL
struct mulle_allocator   mulle_stb_allocator;

#endif
