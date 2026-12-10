//
//  mulle-bitmap.h
//  mulle-bitmap
//
//  Copyright (c) 2021 Nat! - Mulle kybernetiK.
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
// this wily header, should work for Objective-C and C as it doubles as
// our envelope header, but is included in C source
//
#ifndef mulle_bitmap_envelope_h__
#define mulle_bitmap_envelope_h__


#include "include.h"

#define MULLE__BITMAP_VERSION   ((0UL << 20) | (2 << 8) | 0)

#include "CGBitmap.h"
#include "CGBitmap+STBImage.h"
#include "CGBitmap+BMP.h"

// MEMO: used to be hand coded, because stb_image.h is differently placed, but
// thre is probably no good reason any longer
#include "stb_image.h"
#include "stb_image_resize2.h"
#include "stb_image_write.h"
// #include "_mulle-bitmap-provide.h"

#ifdef __has_include
# if __has_include( "_mulle-bitmap-versioncheck.h")
#  include "_mulle-bitmap-versioncheck.h"
# endif
#endif

#endif
