//
//  mulle-color.h
//  mulle-color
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
#ifndef mulle_color_h__
#define mulle_color_h__

#include <mulle-core/mulle-core.h>

#include <stdint.h>

/*
 *  (c) 2021 nat Mulle kybernetiK
 *
 *  version:  major, minor, patch
 */
#define MULLE__COLOR_VERSION  ((0UL << 20) | (0 << 8) | 2)


static inline unsigned int   mulle_color_get_version_major( void)
{
   return( MULLE__COLOR_VERSION >> 20);
}


static inline unsigned int   mulle_color_get_version_minor( void)
{
   return( (MULLE__COLOR_VERSION >> 8) & 0xFFF);
}


static inline unsigned int   mulle_color_get_version_patch( void)
{
   return( MULLE__COLOR_VERSION & 0xFF);
}




#include "CGColor.h"
#include "CGColorConstants.h"
#include "CGColorDiff.h"
#include "CGColorNames.h"

// MEMO: if you remove or add headers, update "clib.json" and then run
//       `mulle-sde clean -g` in MulleCG to get new symlinks
//        in MulleCG/src/mulle-color



MULLE__COLOR_GLOBAL
uint32_t   mulle_color_get_version( void);



/*
 * The versioncheck header can be generated with
 * mulle-project-dependency-versions, but it is optional.
 */
#ifdef __has_include
# if __has_include( "_mulle-color-versioncheck.h")
#  include "_mulle-color-versioncheck.h"
# endif
#endif

#endif


/*
 * extension : mulle-sde/c-demo
 * directory : demo/library
 * template  : .../PROJECT_NAME.h
 * Suppress this comment with `export MULLE_SDE_GENERATE_FILE_COMMENTS=NO`
 */
