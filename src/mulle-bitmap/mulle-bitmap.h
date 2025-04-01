//
// this wily header, should work for Objective-C and C as it doubles as
// our envelope header, but is included in C source
//
#ifndef mulle_bitmap_envelope_h__
#define mulle_bitmap_envelope_h__


#include "include.h"

#define MULLE__BITMAP_VERSION   ((0 << 20) | (0 << 8) | 1)

// hand coded, because stb_image.h is differently placed
#include "CGBitmap.h"
#include "CGBitmap+STBImage.h"
#include "CGBitmap+BMP.h"
#include <stb_image.h>

// #include "_mulle-bitmap-provide.h"

#ifdef __has_include
# if __has_include( "_mulle-layout-versioncheck.h")
#  include "_mulle-bitmap-versioncheck.h"
# endif
#endif

#endif
