//
//  CGColor.c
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
#define _GNU_SOURCE

#include "CGColor.h"

#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <assert.h>
#include <math.h>

// all colors will have alpha set to 0xFF
// unknown is all zero



static inline float   cg__modf( float a, float b)
{
   return fmodf(a, b);
}


static inline float   cg__clampf( float a)
{
   return a < 0.0f ? 0.0f : (a > 1.0f ? 1.0f : a);
}



static inline float   cg__absmodf( float a, float b)
{
   float   c;

   c = fmodf( a, b);
   return( c < 0 ? c + b : c); // (c != 0.0 || a == 0.0) ? c : b);
}



static float   cg__hue( float h, float m1, float m2)
{
   if( h < 0.0f)
      h += 1.0f;
   if( h > 1.0f)
      h -= 1.0f;
   if( h < 1.0f / 6.0f)
      return( m1 + (m2 - m1) * h * 6.0f);
   if( h < 3.0f / 6.0f)
      return( m2);
   if (h < 4.0f / 6.0f)
      return( m1 + (m2 - m1) * (2.0f / 3.0f - h) * 6.0f);
   return( m1);
}



#if USE_OWN_HSLA_CODE
// stolen from @mjackson: https://gist.github.com/mjackson/5311256

// static float  hue2rgb( float p, float q, float t)
// {
//    if( t < 0.0f )
//       t += 1.0f;
//    if( t > 1.0f )
//       t -= 1.0f;
//    if( t < 1.0f / 6.0f)
//       return( p + (q - p) * 6.0f * t);
//    if( t < 1.0f / 2.0f)
//       return( q);
//    if( t < 2.0f / 3.0f)
//       return( p + (q - p) * ( 2.0f / 3.0f - t) * 6.0f);
//    return( p);
// }

/**
 * Converts an HSL color value to RGB. Conversion formula
 * adapted from http://en.wikipedia.org/wiki/HSL_color_space.
 * Assumes h, s, and l are contained in the set [0, 1] and
 * returns r, g, and b in the set [0, 1].
 */
static void   mulle_normalized_hsl_to_normalized_rgb(float hsl[3], float rgb[3])
{
   double   q;
   double   p;

   if( hsl[ 1] == 0)
   {
      rgb[ 0] =
      rgb[ 1] =
      rgb[ 2] = hsl[ 2]; // achromatic
      return;
   }
   q =  hsl[ 2] < 0.5
            ?  hsl[ 2] * (1 + hsl[ 1])
            :  hsl[ 2] + hsl[ 1] - hsl[ 2] * hsl[ 1];
   p = 2 * hsl[ 2] - q;

   rgb[ 0] = cg__hue( p, q, hsl[ 0] + 1.0/3.0);
   rgb[ 1] = cg__hue( p, q, hsl[ 0]);
   rgb[ 2] = cg__hue( p, q, hsl[ 0] - 1.0/3.0);
}
#endif



//
// Stolen from nanovg.
//

CGColor  CGColorMakeWithHSLA(float h, float s, float l, float a)
{
   float     m1, m2;
   CGColor   c;

   assert( s >= 0.0 && s <= 1.0);
   assert( l >= 0.0 && l <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   h = cg__modf(h, 1.0f);
   if( h < 0.0f)
      h += 1.0f;

   assert( h >= 0.0 && h <= 1.0);

   s  = cg__clampf( s);
   l  = cg__clampf( l);
   m2 = l <= 0.5f ? (l * (1 + s)) : (l + s - l * s);
   m1 = 2 * l - m2;

   c.r = cg__clampf( cg__hue( h + 1.0f / 3.0f, m1, m2));
   c.g = cg__clampf( cg__hue( h, m1, m2));
   c.b = cg__clampf( cg__hue( h - 1.0f / 3.0f, m1, m2));
   c.a = a;

   return c;
}

//
// https://stackoverflow.com/questions/17242144/javascript-convert-hsb-hsv-color-to-rgb-accurately/54024653#54024653
//
CGColor   CGColorMakeWithHSVA( float h, float s, float v, float a)
{
   double   r;
   double   g;
   double   b;

   double   i;
   double   f;
   double   p;
   double   q;
   double   t;

   assert( h >= 0.0 && h <= 1.0);
   assert( s >= 0.0 && s <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

  //  h = 360.0 * h;

   i = floorf( h * 6.0f);
   f = h * 6.0f - i;
   p = v * (1.0f - s);
   q = v * (1.0f - f * s);
   t = v * (1.0f - (1.0f - f) * s);

   switch( (int) i % 6)
   {
   case 0  : r = v; g = t; b = p; break;
   case 1  : r = q; g = v; b = p; break;
   case 2  : r = p; g = v; b = t; break;
   case 3  : r = p; g = q; b = v; break;
   case 4  : r = t; g = p; b = v; break;
   default : r = v; g = p; b = q; break;
   }

   r = cg__clampf( r);
   g = cg__clampf( g);
   b = cg__clampf( b);

   return( CGColorMakeWithRGBA( r, g, b, a));
}


// https://stackoverflow.com/questions/17242144/javascript-convert-hsb-hsv-color-to-rgb-accurately/54024653#54024653
void  CGColorGetHSVAComponents( CGColor color, float hsva[ 4])
{
   float   r;
   float   g;
   float   b;

   float   max;
   float   min;
   float   d;
   float   s;
   float   v;
   float   h;

   r = color.r;
   g = color.g;
   b = color.b;

   max = r > g ? (r > b ? r : (g > b ? g : b))
               : (g > b ? g : b);

   min = r < g ? (r < b ? r : (g < b ? g : b))
               : (g < b ? g : b);

   d = max - min;
   s = (max == 0.0f ? 0.0f : d / max);
   v = max;

   if( max == min)
      h = 0.0f;
   else
   {
      if( max == r)
         h = (g - b) + d * (g < b ? 6.0f : 0.0f);
      else
         if( max == g)
            h = (b - r) + d * 2.0f;
         else
            h = (r - g) + d * 4.0f;
      h /= 6.0f * d;
   }
   hsva[ 0] = h;
   hsva[ 1] = s;
   hsva[ 2] = v;
   hsva[ 3] = color.a;
}


CGColor   CGColorMakeWithHSBA( float h, float s, float l, float a)
{
   h = cg__absmodf( h, 1.0);
   s = cg__clampf( s);
   l = cg__clampf( l);
   return( CGColorMakeWithHSVA( h, s, l, a));
}


// stolen from @mjackson: https://gist.github.com/mjackson/5311256
/**
 * Converts an RGB color value to HSL. Conversion formula
 * adapted from http://en.wikipedia.org/wiki/HSL_color_space.
 * returns h, s, and l in the set [0, 1].
 *
 * @param   Number  r       The red color value
 * @param   Number  g       The green color value
 * @param   Number  b       The blue color value
 * @return  Array           The HSL representation
 */
void  CGColorGetHSLAComponents( CGColor color, float hsla[ 4])
{
   float   max;
   float   min;
   float   h;
   float   s;
   float   l;
   float   d;
   float   r;
   float   g;
   float   b;

   r = color.r;
   g = color.g;
   b = color.b;

   max = r > g ? (r > b ? r : (g > b ? g : b))
               : (g > b ? g : b);

   min = r < g ? (r < b ? r : (g < b ? g : b))
               : (g < b ? g : b);


   l = (max + min) / 2.0f;

   if( max == min)
   {
      h = s = 0.0f; // achromatic
   }
   else
   {
      d = max - min;
      s = l > 0.5f ? d / (2.0f - max - min)
                  : d / (max + min);

      if( max == r)
         h = (g - b) / d + (g < b ? 6.0f : 0.0f);
      else
         if( max == g)
            h = (b - r) / d + 2.0f;
         else
            h = (r - g) / d + 4.0f;
      h /= 6.0f;
   }

  hsla[ 0] = h;
  hsla[ 1] = s;
  hsla[ 2] = l;
  hsla[ 3] = color.a;
}


CGColor   CGColorDim( CGColor color, float value)
{
   float   hsla[ 4];

   CGColorGetHSLAComponents( color, hsla);
   hsla[ 2] = cg__clampf( hsla[ 2] - value);
   return( CGColorMakeWithHSLA( hsla[ 0], hsla[ 1], hsla[ 2], hsla[ 3]));
}


CGColor   CGColorByMultiplingSaturation( CGColor color, float factor)
{
   float   hsla[ 4];

   CGColorGetHSLAComponents( color, hsla);
   hsla[ 1] = cg__clampf( hsla[ 1] * factor);
   return( CGColorMakeWithHSLA( hsla[ 0], hsla[ 1], hsla[ 2], hsla[ 3]));
}



// MEMO: we don't clamp anything here, as we want the values for comparison
//       only and appreciate the lack of clamping lossyness
static void   CGColorGetYUVComponents( CGColor color, float yuv[ 3])
{
   // 0,439 + 0,148 + 0,257 = 0,844
   yuv[ 0] = ( (0.257 * color.r) + (0.504 * color.g) + (0.098 * color.b)) * color.a;
   // 0,504 + 0,291 + 0,368 = 1,163
   yuv[ 1] = (-(0.148 * color.r) - (0.291 * color.g) + (0.439 * color.b)) * color.a;
   // 0,098 + 0,439 + 0,071 = 0,608
   yuv[ 2] = ( (0.439 * color.r) - (0.368 * color.g) - (0.071 * color.b)) * color.a;
}


#if 0
static inline float   polarRadius( float x, float y)
{
   return( sqrtf( x * x + y * y));
}


// mulle addition:
static inline float   polarAngle( float x, float y)
{
   if( x == 0.0 && y == 0.0)
      return( 0.0);
   return( atan2f( y, x));
}
#endif


//
// OKLab — perceptually uniform color space by Björn Ottosson.
// https://bottosson.github.io/posts/oklab/
// https://raphlinus.github.io/color/2021/01/18/oklab-critique.html
//
// The OKLab matrices are defined on LINEAR sRGB, so we must linearize
// the gamma-encoded CGColor components before applying the forward
// transform, and re-encode after the inverse transform.
//
// The output components are:
//   Lab[0] = L  (perceptual lightness, 0..1)
//   Lab[1] = a  (green–red axis, roughly -0.5..+0.5)
//   Lab[2] = b  (blue–yellow axis, roughly -0.5..+0.5)
//   Lab[3] = alpha (passed through unchanged)
//
void  CGColorGetOKLabComponents( CGColor color, float Lab[ 4])
{
   float   r_lin, g_lin, b_lin;
   float   l, m, s;
   float   l_, m_, s_;

   // linearize sRGB → linear
   r_lin = CGColorComponentGetLinear( color.r);
   g_lin = CGColorComponentGetLinear( color.g);
   b_lin = CGColorComponentGetLinear( color.b);

   // linear sRGB → approximate cone responses (LMS)
   l  = 0.4122214708f * r_lin + 0.5363325363f * g_lin + 0.0514459929f * b_lin;
   m  = 0.2119034982f * r_lin + 0.6806995451f * g_lin + 0.1073969566f * b_lin;
   s  = 0.0883024619f * r_lin + 0.2817188376f * g_lin + 0.6299787005f * b_lin;

   // cube root (perceptual non-linearity)
   l_ = cbrtf( l);
   m_ = cbrtf( m);
   s_ = cbrtf( s);

   // LMS → OKLab
   Lab[ 0] = 0.2104542553f * l_ + 0.7936177850f * m_ - 0.0040720468f * s_;
   Lab[ 1] = 1.9779984951f * l_ - 2.4285922050f * m_ + 0.4505937099f * s_;
   Lab[ 2] = 0.0259040371f * l_ + 0.7827717662f * m_ - 0.8086757660f * s_;
   Lab[ 3] = color.a;
}


//
// OKLab → sRGB (gamma-encoded CGColor).
//
// This is lossy: OKLab values that map to out-of-gamut linear sRGB are
// clamped to [0, 1] before re-encoding.  A round-trip is therefore not
// exact for all inputs.
//
CGColor   CGColorMakeWithOKLabComponents( float Lab[ 4])
{
   float l, m, s;
   float l_, m_, s_;
   float r_lin, g_lin, b_lin;

   // OKLab → LMS (cube-root domain)
   l_ = Lab[ 0] + 0.3963377774f * Lab[ 1] + 0.2158037573f * Lab[ 2];
   m_ = Lab[ 0] - 0.1055613458f * Lab[ 1] - 0.0638541728f * Lab[ 2];
   s_ = Lab[ 0] - 0.0894841775f * Lab[ 1] - 1.2914855480f * Lab[ 2];

   // undo cube root
   l = l_ * l_ * l_;
   m = m_ * m_ * m_;
   s = s_ * s_ * s_;

   // LMS → linear sRGB
   r_lin = cg__clampf( +4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s);
   g_lin = cg__clampf( -1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s);
   b_lin = cg__clampf( -0.0041960863f * l - 0.7034186147f * m + 1.7076147010f * s);

   // linear → gamma-encoded sRGB
   return( (CGColor) {
      .r = CGColorComponentMakeWithLinear( r_lin),
      .g = CGColorComponentMakeWithLinear( g_lin),
      .b = CGColorComponentMakeWithLinear( b_lin),
      .a = Lab[ 3]
   });
}


// sort colors by what ? hue ? luminance ?
// hue is partly mono-chromatic, partly a mix of red/blue
//
// YUW is doing OK, its not good.
//
// https://www.alanzucconi.com/2015/09/30/colour-sorting/
// https://stackoverflow.com/questions/11850105/hue-to-wavelength-mapping#11857601
// https://stackoverflow.com/questions/1472514/convert-light-frequency-to-rgb
//
// 
int   CGColorCompare( CGColor color, CGColor otherColor)
{
   float     yuv[ 3];
   float     otheryuv[ 3];
//   float     angle;
//   float     otherAngle;
//   float     radius;
//   float     otherRadius;
//   float     crit;
   float     diffY;
   float     diffU;
   float     diffV;

   CGColorGetYUVComponents( color, yuv);   
   CGColorGetYUVComponents( otherColor, otheryuv);
#if 1
      // luminance
      diffY = yuv[ 0] - otheryuv[ 0];
      if( diffY != 0.0)
         return( diffY < 0 ? -1 : +1);

      diffU = yuv[ 1] - otheryuv[ 1];
      if( diffU != 0.0)
         return( diffU < 0 ? -1 : +1);

      diffV = yuv[ 2] - otheryuv[ 2];
      if( diffV != 0.0)
         return( diffV < 0 ? -1 : +1);
#else
   float     tmp;

   // crit = 1.0 / 255;
   //for( crit = 0.1; crit >= 1.0 / 255; crit /= 2.0)
   {
      // luminance
      diffY = yuv[ 0] - otheryuv[ 0];
      if( diffY < -(0.25f / 100.0f) || diffY > (0.25f / 100.0f))
         return( diffY < 0 ? -1 : +1);

      diffU = yuv[ 1] - otheryuv[ 1];
      diffV = yuv[ 2] - otheryuv[ 2];
      if( fabsf( diffU) > fabsf( diffV))
      {
         tmp   = diffV;
         diffV = diffU;
         diffU = tmp;
      }

      if( diffU < -(2.0f / 100.0f) || diffU > (2.0f / 100.0f))
         return( diffU < 0 ? -1 : +1);

      if( diffV < -(2.0f / 100.0f) || diffV > (2.0f / 100.0f))
         return( diffV < 0 ? -1 : +1);

      if( diffV != 0.0)
         return( diffV < 0 ? -1 : +1);

      if( diffU != 0.0)
         return( diffU < 0 ? -1 : +1);

      if( diffY != 0.0)
         return( diffY < 0 ? -1 : +1);
   }
#endif
#if 0
   // we make a polar point uinto YUW space, and sort on angle and radius
   // isn't that much better though
   // (https://en.wikipedia.org/wiki/YUV)
   radius        = polarRadius( yuv[ 2], yuv[ 1]);
   otherRadius   = polarRadius( otheryuv[ 2], otheryuv[ 1]);
   diff = radius - otherRadius;
   if( diff != 0.0)
      return( diff < 0 ? -1 : +1);

   angle         = polarAngle( yuv[ 2], yuv[ 1]);
   otherAngle    = polarAngle( otheryuv[ 2], otheryuv[ 1]);
   diff = angle - otherAngle;
   if( diff != 0.0)
      return( diff < 0 ? -1 : +1);
#endif

   // fallback just in case
   return( memcmp( &color, &otherColor, sizeof( CGColor)));
}


/* doesn't look that good imo
int   CGColorCompare( CGColor color, CGColor otherColor)
{
   float     hsla[ 4];
   float     otherhsla[ 4];
   float     angle;
   float     otherAngle;
   float     radius;
   float     otherRadius;
   float     diff;

   CGColorGetHSLAComponents( color, hsla);   
   CGColorGetHSLAComponents( otherColor, otherhsla);

   // get alpha
   hsla[ 2]      *= hsla[ 3];
   otherhsla[ 2] *= otherhsla[ 3];

   // luminance
   diff = hsla[ 2] - otherhsla[ 2];
   if( diff != 0.0)
      return( diff < 0 ? -1 : +1);

   diff = hsla[ 1] - otherhsla[ 1];
   if( diff != 0.0)
      return( diff < 0 ? -1 : +1);

   diff = hsla[ 0] - otherhsla[ 0];
   if( diff != 0.0)
      return( diff < 0 ? -1 : +1);

   // fallback just in case
   return( memcmp( &color, &otherColor, sizeof( CGColor)));
}
*/

CGColor   CGColorEnsureContrastWithColorAndMargin( CGColor color,
                                                   CGColor otherColor,
                                                   float margin)
{
   float   gray;
   float   otherGray;
   float   diff;

   gray      = CGColorGetGray( color);
   otherGray = CGColorGetGray( otherColor);
   diff      = fabsf( gray - otherGray);
   if( diff >= margin)
      return( color);

   //
   // Contrast is insufficient — push color away from otherColor.
   // (margin - diff) is the shortfall we need to add.
   //
   if( otherGray > gray)
      return( CGColorDim( color, margin - diff));
   return( CGColorLighten( color, margin - diff));
}


// Steal target:
// Terminal colors from tmux
//
// https://github.com/tmux/tmux/blob/dae2868d1227b95fd076fb4a5efa6256c7245943/colour.c
//
// Might be sweet for colorization of log output
//
