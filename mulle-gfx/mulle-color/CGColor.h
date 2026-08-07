//
//  CGColor.h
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
#ifndef cg_color_h__
#define cg_color_h__


#include "include.h"

#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>


#ifndef CG_COLOR_DEFINED

//
// if not compiling with NVGColor it maybe convinient to supply another
// struct name (and layout).
//
# ifndef CG_COLOR_STRUCT_NAME
#  define CG_COLOR_STRUCT_NAME   NVGcolor
# endif

// conceivably one may want to have argb with a different CG_COLOR_STRUCT_NAME
// (not sure if this is worth the trouble though)


# ifndef CG_COLOR_STRUCT_DEFINED
// Its convenient to have this struct named as NVGcolor, otherwise the ivar
// checker of the runtime will notice signature differences, if compiled with
// or without MulleCG ..
//
struct CG_COLOR_STRUCT_NAME
{
   union
   {
      float   rgba[ 4];
      struct
      {
         float  r,g,b,a;
      };
   };
};

#  define CG_COLOR_STRUCT_DEFINED
# endif


typedef struct CG_COLOR_STRUCT_NAME   CGColor;

# define CG_COLOR_DEFINED
#endif

//
// Color Model Invariant
// ---------------------
// CGColor stores gamma-encoded (non-linear) sRGB with STRAIGHT alpha.
// This matches UIColor, nanovg's public API, and what '#ff8844' means.
//
// - nanovg premultiplies internally at the shader boundary; do not feed
//   it premultiplied colors.
// - HSL/HSV/HSB operations work in gamma space (matching CSS and design
//   tools). This is intentional: CGColorDim behaves like CSS brightness.
// - Functions that require linear light (OKLab, luminance) linearize and
//   re-encode internally. The stored representation never changes.
// - Blending on the GPU happens in gamma space (no GL_FRAMEBUFFER_SRGB).
//   If mulle-color ever computes a composite on the CPU it must match
//   the GPU, so it too operates in gamma space for blending.
//
// Components are clamped to [0.0, 1.0]. Extended-range / P3 is not
// supported (the framebuffer is 8-bit non-sRGB, so out-of-range values
// have nowhere to go).
//

typedef void   *CGColorSpace;  // unsure yet, probably an enum later on


// ==========================================================================
#pragma mark - sRGB Transfer Functions
// ==========================================================================
//
// Convert between gamma-encoded sRGB and linear light.  These implement the
// IEC 61966-2-1 piece-wise transfer function (the "sRGB EOTF").
//
// Use these when you need physically meaningful math (luminance, OKLab,
// perceptually uniform interpolation).  For display-referred operations
// (HSL/HSV manipulation, CSS-like brightness) stay in gamma space.
//

static inline float   CGColorComponentGetLinear( float c)
{
   assert( c >= 0.0f && c <= 1.0f);
   if( c <= 0.04045f)
      return( c / 12.92f);
   return( powf( (c + 0.055f) / 1.055f, 2.4f));
}


static inline float   CGColorComponentMakeWithLinear( float c)
{
   assert( c >= 0.0f && c <= 1.0f);
   if( c <= 0.0031308f)
      return( c * 12.92f);
   return( 1.055f * powf( c, 1.0f / 2.4f) - 0.055f);
}


static inline void   CGColorGetLinearRGBAComponents( CGColor color, float linear[ 4])
{
   linear[ 0] = CGColorComponentGetLinear( color.r);
   linear[ 1] = CGColorComponentGetLinear( color.g);
   linear[ 2] = CGColorComponentGetLinear( color.b);
   linear[ 3] = color.a;   // alpha is always linear
}


static inline CGColor   CGColorMakeWithLinearRGBAComponents( float linear[ 4])
{
   return( (CGColor) {
      .r = CGColorComponentMakeWithLinear( linear[ 0]),
      .g = CGColorComponentMakeWithLinear( linear[ 1]),
      .b = CGColorComponentMakeWithLinear( linear[ 2]),
      .a = linear[ 3]
   });
}



//
//// superflous make-pretend cast helper
//static inline CGHexColor   CGUnsignedIntegerAsHexColor( NSUInteger color)
//{
//   return( (CGHexColor) color);
//}
//
//// superflous make-pretend cast helper
//static inline NSUInteger   CGHexColorAsUnsignedInteger( CGHexColor color)
//{
//   return( (NSUInteger) color);
//}

static inline CGColor   CGColorMake( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = a });
}


static inline CGColor   CGColorMakeWithRGBA( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = a });
}



static inline CGColor   CGColorMakeWithRGB( float r, float g, float b)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = 1.0f });
}


static inline CGColor   CGColorMakeWithRGBAComponents( float rgba[ 4])
{
   assert( rgba[ 0] >= 0.0 && rgba[ 0] <= 1.0f);
   assert( rgba[ 1] >= 0.0 && rgba[ 1] <= 1.0f);
   assert( rgba[ 2] >= 0.0 && rgba[ 2] <= 1.0f);
   assert( rgba[ 3] >= 0.0 && rgba[ 3] <= 1.0f);

   return( (CGColor) {
                       .r = rgba[ 0],
                       .g = rgba[ 1],
                       .b = rgba[ 2],
                       .a = rgba[ 3]
                     });
}


static inline CGColor   CGColorMakeWithRGBComponents( float rgb[ 3])
{
   assert( rgb[ 0] >= 0.0 && rgb[ 0] <= 1.0f);
   assert( rgb[ 1] >= 0.0 && rgb[ 1] <= 1.0f);
   assert( rgb[ 2] >= 0.0 && rgb[ 2] <= 1.0f);

   return( (CGColor) {
                       .r = rgb[ 0],
                       .g = rgb[ 1],
                       .b = rgb[ 2],
                       .a = 1.0f
                     });
}


// NVGColor is a float[ 4] in reality
//// MEMO: called "With" because we are not creating an unsigndInteger
//static inline CGColor   CGColorMakeWithHexColor( NSUInteger color)
//{
// return nvgRGBA(
//    (color >> 24) & 0xff,
//    (color >> 16) & 0xff,
//    (color >> 8) & 0xff,
//    (color >> 0) & 0xff);
//}

static inline CGColor   CGColorMakeWithRGBABytes( unsigned char r,
                                                  unsigned char g,
                                                  unsigned char b,
                                                  unsigned char a)
{
   return( (CGColor) {
                       .r = (float) r / 255.0f,
                       .g = (float) g / 255.0f,
                       .b = (float) b / 255.0f,
                       .a = (float) a / 255.0f
                     });
}


static inline CGColor   CGColorMakeWithRGBBytes( unsigned char r,
                                                 unsigned char g,
                                                 unsigned char b)
{
   return( (CGColor) {
                       .r = (float) r / 255.0f,
                       .g = (float) g / 255.0f,
                       .b = (float) b / 255.0f,
                       .a = 1.0f
                     });
}


static inline CGColor   CGColorMakeWithRGBByteComponents( unsigned char rgb[ 3])
{
   return( (CGColor) {
                       .r = (float) rgb[ 0] / 255.0f,
                       .g = (float) rgb[ 1] / 255.0f,
                       .b = (float) rgb[ 2] / 255.0f,
                       .a = 1.0f
                     });
}


static inline CGColor   CGColorMakeWithRGBAByteComponents( unsigned char rgba[ 4])
{
   return( (CGColor) {
                       .r = (float) rgba[ 0] / 255.0f,
                       .g = (float) rgba[ 1] / 255.0f,
                       .b = (float) rgba[ 2] / 255.0f,
                       .a = (float) rgba[ 3] / 255.0f
                     });
}


static inline CGColor   CGColorMakeWithHexColor( CGHexColor color)
{
   return CGColorMakeWithRGBABytes(
       (color >> 24) & 0xff,
       (color >> 16) & 0xff,
       (color >> 8) & 0xff,
       (color >> 0) & 0xff);
}


static inline CGHexColor   CGHexColorMakeWithColor( CGColor color)
{
   return( CGHexColorMakeWithRGBA( color.r, color.g, color.b, color.a));
}



// MEMO: why is WithHSLAComponents better, because it hints that the
//       resulting color is NOT hsla, but still rgba
//
// here alpha is not like nvg 0-255 but 0-1
MULLE__COLOR_GLOBAL
CGColor  CGColorMakeWithHSLA(float h, float s, float l, float a);

static inline CGColor   CGColorMakeWithHSLAComponents( float hsla[ 4])
{
   return( CGColorMakeWithHSLA( hsla[ 0], hsla[ 1], hsla[ 2], hsla[ 3]));
}

// Returns color value specified by hue, saturation and lightness.
// HSL values are all in range [0..1], alpha will be set to 1.0.
// 1.0 and 0.0 are the same hue though !
static inline CGColor   CGColorMakeWithHSL( float h, float s, float l)
{
   return( CGColorMakeWithHSLA( h, s, l, 1.0));
}


static inline CGColor   CGColorMakeWithHSLComponents( float hsl[ 3])
{
   return( CGColorMakeWithHSL( hsl[ 0], hsl[ 1], hsl[ 2]));
}


// this is additonal code, not found in nanoVG
// hue is 0-1 (not 0-360)
// 1.0 and 0.0 are the same hue though !
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithHSVA( float h, float s, float v, float a);

static inline CGColor   CGColorMakeWithHSVAComponents( float hsva[ 4])
{
   return( CGColorMakeWithHSVA( hsva[ 0], hsva[ 1], hsva[ 2], hsva[ 3]));
}


// HSV values are all in range [0..1], alpha will be set to 1.0.
// 1.0 and 0.0 are the same hue though !
static inline CGColor   CGColorMakeWithHSV( float h, float s, float v)
{
   return( CGColorMakeWithHSVA( h, s, v, 1.0));
}


static inline CGColor   CGColorMakeWithHSVComponents( float hsv[ 3])
{
   return( CGColorMakeWithHSV( hsv[ 0], hsv[ 1], hsv[ 2]));
}


// float values are clamped down in HSBA (!) (but not in HSVA)
// 1.0 and 0.0 are the same hue though !
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithHSBA( float h, float s, float b, float a);


static inline CGColor   CGColorMakeWithHSBAComponents( float hsba[ 4])
{
   return( CGColorMakeWithHSBA( hsba[ 0], hsba[ 1], hsba[ 2], hsba[ 3]));
}


static inline CGColor   CGColorMakeWithHSB( float h, float s, float b)
{
   return( CGColorMakeWithHSBA( h, s, b, 1.0));
}

static inline CGColor   CGColorMakeWithHSBComponents( float hsb[ 3])
{
   return( CGColorMakeWithHSB( hsb[ 0], hsb[ 1], hsb[ 2]));
}


//
// OKLab — perceptually uniform color space (Björn Ottosson, 2020).
//
// Input/output components are:
//   Lab[0] = L  (perceptual lightness, 0.0 to 1.0)
//   Lab[1] = a  (green–red opponent axis, approx -0.5 to +0.5)
//   Lab[2] = b  (blue–yellow opponent axis, approx -0.5 to +0.5)
//   Lab[3] = alpha (passed through unchanged)
//
// Conversion linearizes sRGB internally.  The round-trip is lossy for
// colors that map outside the sRGB gamut in the intermediate step.
//
MULLE__COLOR_GLOBAL
CGColor   CGColorMakeWithOKLabComponents( float Lab[ 4]);

static inline CGColor   CGColorMakeWithOKLab( float L, float a, float b, float alpha)
{
   return( CGColorMakeWithOKLabComponents( (float [ 4]) { L, a, b, alpha}));
}

MULLE__COLOR_GLOBAL
void  CGColorGetOKLabComponents( CGColor color, float Lab[ 4]);


static inline CGColor   CGColorMakeRandom( CGHexColor color, CGHexColor mask)
{
   CGHexColor   bits;

   //
   // rand() may return only 31 bits (RAND_MAX=0x7FFFFFFF on glibc),
   // so we combine two calls to fill all 32 bits of the mask.
   //
   bits   = ((CGHexColor) rand() << 16) ^ (CGHexColor) rand();
   color &= ~mask;
   color |= bits & mask;
   return( CGColorMakeWithHexColor( color));
}


static inline CGColor   CGColorMakeRandomOpaque( void)
{
   return( CGColorMakeRandom( 0xFF, 0xFFFFFF00));
}


static inline CGColor   CGColorMakeRandomHueOpaque( void)
{
   return( CGColorMakeWithHSV( rand() / (double) RAND_MAX, 1.0, 1.0));
}


static inline CGColor   CGColorMakeRandomHueOpaqueMinMax( float min, float max)
{
   return( CGColorMakeWithHSV( min + ((max - min) * (rand() / (double) RAND_MAX)),
                               1.0,
                               1.0));
}


static inline int    CGColorGetNumberOfComponents( CGColor color)
{
   return( 4);
}


static inline void   CGColorGetRGBAComponents( CGColor color, float rgba[ 4])
{
   rgba[ 0] = color.r;
   rgba[ 1] = color.g;
   rgba[ 2] = color.b;
   rgba[ 3] = color.a;
}


//static inline NSUInteger   CGColorGetUnsignedInteger( CGColor color)
//{
//   return( ((uint32_t) (color.r * 0xFF) << 24)
//         | ((uint32_t) (color.g * 0xFF) << 16)
//         | ((uint32_t) (color.b * 0xFF) << 8)
//         | ((uint32_t) (color.a * 0xFF)));
//}
//

static inline CGHexColor   CGColorGetHexColor( CGColor color)
{
   return( ((CGHexColor) (color.r * 0xFF) << 24)
         | ((CGHexColor) (color.g * 0xFF) << 16)
         | ((CGHexColor) (color.b * 0xFF) << 8)
         | ((CGHexColor) (color.a * 0xFF))
);
}


static inline CGColor   CGColorMakeWithGray( float gray)
{
   return( CGColorMakeWithRGBA( gray, gray, gray, 1.0));
}

static inline CGColor   CGColorMakeWithGrayByte( unsigned char gray)
{
   return( CGColorMakeWithRGBABytes( gray, gray, gray, 255));
}


static inline CGColor   CGColorMakeWithGrayAlpha( float gray, float alpha)
{
   return( CGColorMakeWithRGBA( gray, gray, gray, alpha));
}

static inline CGColor   CGColorMakeWithGrayAlphaBytes( unsigned char gray, unsigned char alpha)
{
   return( CGColorMakeWithRGBABytes( gray, gray, gray, alpha));
}



static inline float   CGColorGetGray( CGColor color)
{
   return( ( (0.2125f * color.r)
           + (0.7154f * color.g)
           + (0.0721f * color.b)
           ) * color.a);
}


//
// CGColorGetLuminance — relative luminance (Y) per WCAG 2.x / IEC 61966-2-1.
//
// This linearizes the sRGB components first, then applies Rec. 709
// coefficients. The result is a physically meaningful measure of brightness
// in the range [0.0, 1.0] (not scaled by alpha).
//
// Use this for:
//   - WCAG contrast ratio calculations
//   - Perceptually correct text color selection
//   - Any comparison where "lighter" must mean "more photons"
//
// Use CGColorGetGray instead when you want a cheap display-referred luma
// (e.g. sorting, quick thresholding without accuracy requirements).
//
static inline float   CGColorGetLuminance( CGColor color)
{
   float   r_lin;
   float   g_lin;
   float   b_lin;

   r_lin = CGColorComponentGetLinear( color.r);
   g_lin = CGColorComponentGetLinear( color.g);
   b_lin = CGColorComponentGetLinear( color.b);
   return( 0.2126f * r_lin + 0.7152f * g_lin + 0.0722f * b_lin);
}


//
// CGColorGetContrastRatio — WCAG 2.x contrast ratio between two colors.
//
// Returns a value in the range [1.0, 21.0].  WCAG AA requires >= 4.5 for
// normal text, >= 3.0 for large text.  WCAG AAA requires >= 7.0 / 4.5.
//
// Both colors are treated as fully opaque for this calculation (alpha is
// ignored); composite against the background first if transparency matters.
//
static inline float   CGColorGetContrastRatio( CGColor a, CGColor b)
{
   float   la;
   float   lb;
   float   lighter;
   float   darker;

   la = CGColorGetLuminance( a);
   lb = CGColorGetLuminance( b);
   if( la > lb)
   {
      lighter = la;
      darker  = lb;
   }
   else
   {
      lighter = lb;
      darker  = la;
   }
   return( (lighter + 0.05f) / (darker + 0.05f));
}

// this is 'Y' of YUV scaled to 0..1
//
//static inline float   CGColorGetGray( CGColor color)
//{
//   float   y;
//
//   y   = (0.257f * color.r) + (0.504f * color.g) + (0.098f * color.b);
//   y  *= (1.0f / (0.257f + 0.504f + 0.098f)); // scale to 1.0
//   return( y * color.a);
//}


MULLE__COLOR_GLOBAL
void  CGColorGetHSLAComponents( CGColor color, float hsla[ 4]);

// this is the same as HSBA, third parameter is weird brightness :)
// Lossless back and forth conversion between RGBA and HSBA is not possible.
// Nanovg only works with RGBA. It's best to keep HSBA separate operate on
// it and then convert to RGBA for actual drawing.
//
MULLE__COLOR_GLOBAL
void  CGColorGetHSVAComponents( CGColor color, float hsva[ 4]);

// HSL values are all in range [0..1], alpha will be set to 1.0
static inline void
   CGColorGetHSBAComponents( CGColor color, float hsba[ 4])
{
   CGColorGetHSVAComponents( color, hsba);
}



static inline float   CGColorGetAlpha( CGColor color)
{
   return( color.a);
}


//
// uses HSLA to dim. So you can achieve black and white, but its gonna
// be lossy.
//
MULLE__COLOR_GLOBAL
CGColor   CGColorDim( CGColor color, float value);


static inline CGColor   CGColorLighten( CGColor color, float value)
{
   return( CGColorDim( color, -value));
}

MULLE__COLOR_GLOBAL
CGColor   CGColorByMultiplingSaturation( CGColor color, float factor);


static inline CGColor   CGColorDesaturate( CGColor color, float value)
{
   assert( value >= 0.0 && value <= 1.0);
   return( CGColorByMultiplingSaturation( color, 1.0 - value));
}


// this is maybe a bit weird. The idea is to say you want 0.1 more saturation
// so in effect 110%
static inline CGColor   CGColorSaturate( CGColor color, float value)
{
   assert( value >= 0.0 && value <= 1.0);
   return( CGColorByMultiplingSaturation( color, 1.0 + value));
}


static inline CGColor   CGColorInvertRGB( CGColor color)
{
   return( CGColorMakeWithRGBA( 1.0 - color.r,
                                1.0 - color.g,
                                1.0 - color.b,
                                color.a));
}


static inline CGColor   CGColorInvertRGBA( CGColor color)
{
   return( CGColorMakeWithRGBA( 1.0 - color.r,
                                1.0 - color.g,
                                1.0 - color.b,
                                1.0 - color.a));
}


/*
   CGColorSuggestTextColor — choose black or white text for readability.

   Uses relative luminance (linear light) with a threshold derived from
   the WCAG contrast ratio formula.  Black and white have equal contrast
   against a background at luminance ~0.179.  We use that as the crossover
   rather than the naive 0.5 in gamma space, which mis-classifies many
   mid-tone backgrounds.
*/

static inline CGColor   CGColorSuggestTextColor( CGColor color)
{
   return( CGColorGetLuminance( color) > 0.179f
           ? CGColorMake( 0.0f, 0.0f, 0.0f, 1.0f)
           : CGColorMake( 1.0f, 1.0f, 1.0f, 1.0f));
}


MULLE__COLOR_GLOBAL
CGColor   CGColorEnsureContrastWithColorAndMargin( CGColor color,
                                                   CGColor otherColor,
                                                   float margin);


static inline CGColor   CGColorEnsureContrastWithColor( CGColor color, CGColor otherColor)
{
   return( CGColorEnsureContrastWithColorAndMargin( color, otherColor, 0.25));
}


static inline int   CGAlphaIsTransparentWithBitDepth( float a, unsigned int depth)
{
   double   threshold;
   int      is_transparent;

   threshold       = 0.5 / (1LL << depth); // (((1LL << depth) / 2) - 1));
   is_transparent  = (double) a < threshold;
   return( is_transparent);
}


static inline int   CGAlphaIsTransparent( float a)
{
   return( CGAlphaIsTransparentWithBitDepth( a, 16));
}


static inline int   CGAlphaIsOpaqueWithBitDepth( float a, unsigned int depth)
{
   double   threshold;
   int      is_opaque;

   threshold = 1.0 - 0.5 / (1LL << depth); // (((1LL << depth) / 2) - 1));
   is_opaque = (double) a >= threshold;
   return( is_opaque);
}


static inline int   CGAlphaIsOpaque( float a)
{
   return( CGAlphaIsOpaqueWithBitDepth( a, 16));  // assume rounding up and 16 bit color depth
}


static inline int   CGColorIsTransparent( CGColor color)
{
   return( CGAlphaIsTransparent( color.a));
}


static inline int   CGColorIsOpaque( CGColor color)
{
   return( CGAlphaIsOpaque( color.a));
}


static inline CGColor   CGColorBySettingAlpha( CGColor color, float alpha)
{
   color.a = alpha;
   return( color);
}

static inline CGColor   CGColorSetAlpha( CGColor color, float alpha)
{
   color.a = alpha;
   return( color);
}


static inline CGColor   CGColorAddAlpha( CGColor color, float alpha)
{
   color.a += alpha;
   return( color);
}


static inline CGColor   CGColorSubtractAlpha( CGColor color, float alpha)
{
   color.a -= alpha;
   return( color);
}


static inline CGColor   CGColorMultiplyAlpha( CGColor color, float alpha)
{
   color.a *= alpha;
   return( color);
}


// same logic as  CGAlphaIsTransparentWithBitDepth
static inline int   CGSaturationIsDesaturated( float a)
{
   return( CGAlphaIsTransparentWithBitDepth( a, 16));
}



static inline int   CGColorEqualToColor( CGColor color, CGColor other)
{
   // CGColor is not really a ref..
   return( ! memcmp( &color, &other, sizeof( CGColor)));
}


//
// Somewhat useful of sorting colors in a somewhat pleasing visual manner
// Don't expect much...
//
MULLE__COLOR_GLOBAL
int   CGColorCompare( CGColor color, CGColor otherColor);


#endif
