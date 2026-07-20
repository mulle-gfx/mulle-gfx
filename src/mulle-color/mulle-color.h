#ifndef mulle_color_h__
#define mulle_color_h__

#include <mulle-core/mulle-core.h>

#include <stdint.h>

/*
 *  (c) 2021 nat Mulle kybernetiK
 *
 *  version:  major, minor, patch
 */
#define MULLE__COLOR_VERSION  ((0 << 20) | (0 << 8) | 1)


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
