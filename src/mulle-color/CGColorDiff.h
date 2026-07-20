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
