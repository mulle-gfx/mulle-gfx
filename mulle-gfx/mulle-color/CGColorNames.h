//
//  CGColorNames.h
//  mulle-color
//
//  Copyright (c) 2023 Nat! - Mulle kybernetiK.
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
#ifndef cg_color_names_h__
#define cg_color_names_h__


#include "include.h"

#include "CGColor.h"


//
// CGColorMakeWithUTF8String — parse a color from text.
//
// Supported formats:
//   "#rgb", "#rgba", "#rrggbb", "#rrggbbaa"
//   "rgb(r,g,b)", "rgba(r,g,b,a)"
//   "hsl(h,s,l)", "hsla(h,s,l,a)"   (with %, deg, rad, grad, turn units)
//   Named colors: "red", "goldenrod", etc. (~147 CSS/HTML names)
//
// Returns CGColorMakeWithHexColor(CGHexColorNotFound) on failure (which is
// transparent black 0x00000000 — indistinguishable from a valid color).
//
// NOTE: Color-to-string serialization (CGColorGetUTF8String) is provided
// by MulleUIBase, not by mulle-color itself.
//
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);

static inline CGColor   CGColorMakeWithRandomName( void)
{
   return( CGColorMakeWithHexColor( CGHexColorMakeWithRandomName()));
}


static inline CGColor   CGColorMakeWithNameAtIndex( unsigned int index)
{
   CGHexColor   hexColor;

   hexColor = CGHexColorMakeWithNameAtIndex( index);
   return( CGColorMakeWithHexColor( hexColor));
}


static inline char  *CGColorNameAtIndex( unsigned int index)
{
   return( CGHexColorNameAtIndex( index));
}


MULLE__COLOR_GLOBAL
char   *CGColorGetCommonName( CGColor color);


#endif
