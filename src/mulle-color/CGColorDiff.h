//
//  CGColorDiff.h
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
#ifndef cg_color_diff_h__
#define cg_color_diff_h__


#include "include.h"

// inherit includes from CGColor.h as they are a bit special
#include "CGColor.h"


// this must be exactly as large as CGColor, it's only here to provide
// a bit more readability, instead of storing diffs into fake CGColors
typedef struct CGColorDiff
{
   float    v[ 4];
} CGColorDiff;


#define CGColorDiffZero   ((CGColorDiff) { 0 })



union CGColorOrColorDiff
{
   CGColor       color;
   CGColorDiff   diff;
};

typedef union CGColorOrColorDiff   CGColorOrColorDiff;

#define CGColorOrColorDiffZero    ((CGColorOrColorDiff) { 0 })



static inline CGColorDiff   CGColorDiffMake( float v0, float v1, float v2, float v3)
{
   MULLE_C_ASSERT( sizeof( CGColor) == sizeof( CGColorDiff));
   return( (CGColorDiff) { .v = { v0, v1, v2, v3 } });
}


static inline CGColorDiff   CGColorDiffMakeWithComponents( float value[ 4])
{
   return( (CGColorDiff) { .v = {
                                  value[ 0],
                                  value[ 1],
                                  value[ 2],
                                  value[ 3]
                                 }
                         });
}


static inline CGColorDiff   CGColorDiffAdd( CGColorDiff a, CGColorDiff b)
{
   return( (CGColorDiff) { .v = {
                                  a.v[ 0] + b.v[ 0],
                                  a.v[ 1] + b.v[ 1],
                                  a.v[ 2] + b.v[ 2],
                                  a.v[ 3] + b.v[ 3]
                                }
                         });
}


static inline CGColorDiff   CGColorDiffSubtract( CGColorDiff a, CGColorDiff b)
{
   return( (CGColorDiff) { .v = {
                                  a.v[ 0] - b.v[ 0],
                                  a.v[ 1] - b.v[ 1],
                                  a.v[ 2] - b.v[ 2],
                                  a.v[ 3] - b.v[ 3]
                                }
                         });
}


MULLE__COLOR_GLOBAL
CGColor   CGColorAddDiff( CGColor a, CGColorDiff b);


MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithInterpolatedHSBAComponents( float hsba_start[ 4], 
                                                     float hsba_end[ 4], 
                                                     double x);


static inline void
   CGHSBAComponentsPrepareForInterpolation( float start[ 4], float end[ 4])
{
   float    distance[ 3];

   // also since the hue can wrap around, we may use a higher or lower
   // value to shorten the distance

   distance[ 0] = start[ 0] - end[ 0];
   distance[ 1] = start[ 1] - end[ 1];
   distance[ 2] = start[ 2] - end[ 2];

   if( distance[ 0] > 0.5)  // e.g. 0.8 -> 0.1 : change to -0.2 -> 0.1
   {
      start[ 0]    = start[ 0] - 1.0;
      distance[ 0] = start[ 0] - end[ 0];
   }
   else
      if( distance[ 0] < -0.5)  // e.g. 0.2 -> 0.9 : change to 1.2 -> 0.9
      {
         start[ 0]   += 1.0;
         distance[ 0] = start[ 0] - end[ 0];
      }

   //
   // if we increase the saturation we move the start hue closer to the end
   // as the change will only be apparent mid animation
   if( start[ 1] < end[ 1])
      start[ 0] += (distance[ 0] / 2.0) * (start[ 1] - end[ 1]);
   else
      end[ 0] -= (distance[ 0] / 2.0) * (end[ 1] - start[ 1]);

   distance[ 0] = start[ 0] - end[ 0];

   //
   // the more transparent a color, the less value it can have on the hue
   // saturation brightness or ? So reduce distances for each component
   //
   if( start[ 3] < end[ 3])
   {
      start[ 0] += (distance[ 0] / 2.0) * (start[ 3] - end[ 3]);
      start[ 1] += (distance[ 1] / 2.0) * (start[ 3] - end[ 3]);
      start[ 2] += (distance[ 2] / 2.0) * (start[ 3] - end[ 3]);
   }
   else
   {
      end[ 0] -= (distance[ 0] / 2.0) * (end[ 3] - start[ 3]);
      end[ 1] -= (distance[ 1] / 2.0) * (end[ 3] - start[ 3]);
      end[ 2] -= (distance[ 2] / 2.0) * (end[ 3] - start[ 3]);
   }
}


// sic! unused by CABasicAnimation+CGColor
MULLE__COLOR_GLOBAL
CGColor   CGColorInterpolate( CGColor start, CGColor end, double x);

MULLE__COLOR_GLOBAL
CGColorDiff   CGColorInterpolateAdditive( CGColor start, CGColor end, double x);

#endif
