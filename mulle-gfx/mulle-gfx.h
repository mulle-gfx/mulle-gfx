#ifndef mulle_gfx_h__
#define mulle_gfx_h__

#include "include.h"

#include <stdint.h>

/*
 *  (c) 2023 nat <|ORGANIZATION|>
 *
 *  version:  major, minor, patch
 */
#define MULLE__GFX_VERSION  ((0UL << 20) | (7 << 8) | 57)


static inline unsigned int   mulle_gfx_get_version_major( void)
{
   return( MULLE__GFX_VERSION >> 20);
}


static inline unsigned int   mulle_gfx_get_version_minor( void)
{
   return( (MULLE__GFX_VERSION >> 8) & 0xFFF);
}


static inline unsigned int   mulle_gfx_get_version_patch( void)
{
   return( MULLE__GFX_VERSION & 0xFF);
}


MULLE__GFX_GLOBAL
uint32_t   mulle_gfx_get_version( void);


#include <mulle-core/mulle-core.h>

#include <mulle-hexcolor/mulle-hexcolor.h>
#include <mulle-color/mulle-color.h>

#include <mulle-bitmap/mulle-bitmap.h>
#include <mulle-fparray/mulle-fparray.h>
#include <mulle-frame/mulle-frame.h>
#include <mulle-geometry/mulle-geometry.h>
#include <mulle-quadtree/mulle-quadtree.h>
#include <mulle-layout/mulle-layout.h>
#include <mulle-path/mulle-path.h>

/*
 * The versioncheck header can be generated with
 * mulle-project-dependency-versions, but it is optional.
 */
#ifdef __has_include
# if __has_include( "_mulle-gfx-versioncheck.h")
#  include "_mulle-gfx-versioncheck.h"
# endif
#endif

#endif
