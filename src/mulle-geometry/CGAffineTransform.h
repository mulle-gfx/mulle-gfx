//******************************************************************************
//
// Copyright (c) Microsoft. All rights reserved.
//
// This code is licensed under the MIT License (MIT).
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//
//******************************************************************************
#ifndef cg_affine_transform_h__
#define cg_affine_transform_h__

#include "include.h"

#include "CGGeometry.h"
#include <string.h>


// CGAffineTransform is structurally identical to the nanoVG transform
typedef struct
{
    CGFloat a;
    CGFloat b;
    CGFloat c;
    CGFloat d;
    CGFloat tx;
    CGFloat ty;
} CGAffineTransform;

// MEMO: not sure this exists in CG
typedef CGAffineTransform   *CGAffineTransformRef;


MULLE__GEOMETRY_GLOBAL
const CGAffineTransform   CGAffineTransformIdentity;

static inline CGAffineTransform   CGAffineTransformMakeInline( CGFloat a,
                                                               CGFloat b,
                                                               CGFloat c,
                                                               CGFloat d,
                                                               CGFloat tx,
                                                               CGFloat ty)
{
   return( (CGAffineTransform){ .a = a,
                                .b = b,
                                .c = c,
                                .d = d,
                                .tx = tx,
                                .ty = ty });
}


static inline CGAffineTransform   CGAffineTransformMakeIdentityInline( void)
{
   return( (CGAffineTransform){ .a = 1.0,
                                .b = 0.0,
                                .c = 0.0,
                                .d = 1.0,
                                .tx = 0.0,
                                .ty = 0.0 });
}



static inline CGAffineTransform   CGAffineTransformMakeTranslationInline( CGPoint t)
{
   return( (CGAffineTransform){ .a = 1.0,
                                .b = 0.0,
                                .c = 0.0,
                                .d = 1.0,
                                .tx = t.x,
                                .ty = t.y });
}


static inline CGAffineTransform   CGAffineTransformMakeScaleInline( CGVector s)
{
   return( (CGAffineTransform){ .a = s.dx,
                                .b = 0.0,
                                .c = 0.0,
                                .d = s.dy,
                                .tx = 0.0,
                                .ty = 0.0 });
}


static inline CGAffineTransform   CGAffineTransformMakeSkewInline( CAAngle sx, CAAngle sy)
{
   return( (CGAffineTransform){ .a = 1.0,
                                .b = tanf( CAAngleToRadians( sy)),
                                .c = tanf( CAAngleToRadians( sx)),
                                .d = 1.0,
                                .tx = 0.0,
                                .ty = 0.0 });
}


static inline CGAffineTransform   CGAffineTransformMakeSkewXInline( CAAngle sx)
{
   return( (CGAffineTransform){ .a  = 1.0,
                                .b  = 0.0,
                                .c  = tanf( CAAngleToRadians( sx)),
                                .d  = 1.0,
                                .tx = 0.0,
                                .ty = 0.0 });
}


static inline CGAffineTransform   CGAffineTransformMakeSkewYInline( CAAngle sy)
{
   return( (CGAffineTransform){ .a  = 1.0,
                                .b  = tanf( CAAngleToRadians( sy)),
                                .c  = 0.0,
                                .d  = 1.0,
                                .tx = 0.0,
                                .ty = 0.0 });
}


#define CG_ANGLE_IS_NEAR( val, comp, amt) (fabsf((val) - (comp)) <= (amt))

//
// Many of these functions are actually too big for inlining
// nevertheless especially for constants there might be nice gains
// So its up to you, to choose either the inlining version or the
// non-inlining version
//
static inline CGAffineTransform   _CGAffineTransformMakeRotationRadiansInline( CGFloat radians, CGFloat tooSmall)
{
   CGAffineTransform   ret;
   CGFloat             quarter;
   int                 index;

   // Snap to the nearest quarter turn if we are within tooSmall radians of it.
   // All four quadrants need this, not just 90 degrees: sinf( CA_2xPI) is
   // 1.7e-07 rather than 0, so an unsnapped full turn rotates its input by a
   // hair and grows the bounding box of a rotated rect.
   // Reduce first: the snap casts quarter to int, which is undefined for
   // large angles. For |radians| < 2*PI this is exact, so ordinary angles
   // keep their existing result.
   radians = fmodf( radians, M_PI_2f * 4.0f);
   quarter = roundf( radians / M_PI_2f);
   if( fabsf( radians - quarter * M_PI_2f) <= tooSmall)
   {
      index = (int) quarter % 4;
      if( index < 0)
         index += 4;

      switch( index)
      {
      case 1  :  ret.a =  0.0f; ret.b =  1.0f; break;
      case 2  :  ret.a = -1.0f; ret.b =  0.0f; break;
      case 3  :  ret.a =  0.0f; ret.b = -1.0f; break;
      default :  ret.a =  1.0f; ret.b =  0.0f; break;
      }

      ret.c  = -ret.b;
      ret.d  =  ret.a;
      ret.tx =  0.0f;
      ret.ty =  0.0f;

      return( ret);
   }

   ret.a  = cosf( radians);
   ret.b  = sinf( radians);
   ret.c  = -ret.b;
   ret.d  = ret.a;
   ret.tx = 0.0f;
   ret.ty = 0.0f;

   return ret;
}


static inline CGAffineTransform   CGAffineTransformMakeRotationRadiansInline( CGFloat radians)
{
   return( _CGAffineTransformMakeRotationRadiansInline( radians, 1e-6));
}


static inline CGAffineTransform   CGAffineTransformMakeRotationInline( CARotation rotation)
{
   CGFloat   radians;

   radians = CARotationToRadiansAsRotation( rotation);
   return( CGAffineTransformMakeRotationRadiansInline( radians));
}


static inline CGAffineTransform
   CGAffineTransformConcatInline( CGAffineTransform t2, CGAffineTransform t1)
{
    CGAffineTransform   ret;

    ret.a  = t2.a * t1.a + t2.b * t1.c;
    ret.b  = t2.a * t1.b + t2.b * t1.d;
    ret.c  = t2.c * t1.a + t2.d * t1.c;
    ret.d  = t2.c * t1.b + t2.d * t1.d;
    ret.tx = t2.tx * t1.a + t2.ty * t1.c + t1.tx;
    ret.ty = t2.tx * t1.b + t2.ty * t1.d + t1.ty;

    return ret;
}


static inline CGAffineTransform
   _CGAffineTransformRotateRadiansInline( CGAffineTransform t, CGFloat value, CGFloat tooSmall)
{
    CGAffineTransform   ret;

    ret = _CGAffineTransformMakeRotationRadiansInline( value, tooSmall);
    ret = CGAffineTransformConcatInline( ret, t);

    return ret;
}

static inline CGAffineTransform
   CGAffineTransformRotateRadiansInline( CGAffineTransform t, CGFloat value)
{
    return( _CGAffineTransformRotateRadiansInline( t, value, 1e-6));
}


static inline CGAffineTransform
   CGAffineTransformRotateInline( CGAffineTransform t, CARotation rotation)
{
    CGAffineTransform   ret;

    ret = CGAffineTransformMakeRotationInline( rotation);
    ret = CGAffineTransformConcatInline( ret, t);

    return ret;
}

static inline CGAffineTransform
   CGAffineTransformTranslateInline( CGAffineTransform t, CGPoint point)
{
    CGAffineTransform   ret;

    ret = CGAffineTransformMakeTranslationInline( point);
    ret = CGAffineTransformConcatInline( ret, t);

    return ret;
}


static inline CGAffineTransform
   CGAffineTransformScaleInline( CGAffineTransform t, CGVector s)
{
    CGAffineTransform   ret;

    ret = CGAffineTransformMakeScaleInline( s);
    return( CGAffineTransformConcatInline( ret, t));
}


static inline CGAffineTransform
   _CGAffineTransformInvertInline( CGAffineTransform t, CGFloat tooSmall)
{
   CGAffineTransform   ret;
   float               determinant;
   float               scale;

   determinant = (t.a * t.d - t.c * t.b);

   // NOTE: tooSmall is meant to be an epsilon relative to the matrix's own
   //       scale, not an absolute cutoff. The determinant scales
   //       quadratically with the magnitude of the matrix coefficients
   //       (e.g. a transform that just scales down by 1000x has a tiny
   //       determinant despite being perfectly well-conditioned and
   //       invertible). So scale the threshold by the largest coefficient
   //       magnitude squared, to avoid false positives on legitimate
   //       small- or large-scale transforms while still catching truly
   //       singular ones (determinant is zero regardless of scale).
   scale = CGFloatMaximum( CGFloatMaximum( fabsf( t.a), fabsf( t.b)),
                           CGFloatMaximum( fabsf( t.c), fabsf( t.d)));
   tooSmall *= CGFloatMaximum( scale * scale, tooSmall);

   if( fabsf( determinant) < tooSmall)
   {
      return( CGAffineTransformMakeIdentityInline());
   }

   ret.a  = t.d / determinant;
   ret.b  = -t.b / determinant;
   ret.c  = -t.c / determinant;
   ret.d  = t.a / determinant;
   ret.tx = (-t.d * t.tx + t.c * t.ty) / determinant;
   ret.ty = (t.b * t.tx - t.a * t.ty) / determinant;

   return ret;
}


static inline CGAffineTransform
   CGAffineTransformInvertInline( CGAffineTransform t)
{
   return( _CGAffineTransformInvertInline( t, 1e-6));
}



/* Copyright (c) 2006-2007 Christopher J. W. Lloyd
Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/


static inline CGPoint
   CGPointApplyAffineTransformInline( CGPoint point, CGAffineTransform t)
{
    CGPoint p;

    p.x = t.a * point.x + t.c * point.y + t.tx;
    p.y = t.b * point.x + t.d * point.y + t.ty;

    return p;
}


static inline CGSize
   CGSizeApplyAffineTransformInline( CGSize size, CGAffineTransform t)
{
    return( (CGSize)
    {
        .width  = t.a * size.width + t.c * size.height,
        .height = t.b * size.width + t.d * size.height
    });
}


//
// This can pretty big...
//
//
// Core Graphics returns the smallest rectangle that contains the four
// transformed corners. For translation and non-negative scaling that bounding
// box is the transformed origin plus the linear part applied to the size, so
// that path is kept: it is faster and bit-identical to previous releases.
// Rotation, skew and mirroring need the corners.
//
static inline CGRect
   CGRectApplyAffineTransformInline( CGRect rect, CGAffineTransform t)
{
   CGPoint   p[ 4];
   CGRect    result;

   if( t.b == 0.0 && t.c == 0.0 && t.a >= 0.0 && t.d >= 0.0 &&
       rect.size.width >= 0.0 && rect.size.height >= 0.0)
   {
      result.origin = CGPointApplyAffineTransformInline( rect.origin, t);
      result.size   = CGSizeApplyAffineTransformInline( rect.size, t);
      return( result);
   }

   p[ 0] = CGPointApplyAffineTransformInline( CGPointMake( rect.origin.x,
                                                          rect.origin.y), t);
   p[ 1] = CGPointApplyAffineTransformInline( CGPointMake( rect.origin.x + rect.size.width,
                                                          rect.origin.y), t);
   p[ 2] = CGPointApplyAffineTransformInline( CGPointMake( rect.origin.x + rect.size.width,
                                                          rect.origin.y + rect.size.height), t);
   p[ 3] = CGPointApplyAffineTransformInline( CGPointMake( rect.origin.x,
                                                          rect.origin.y + rect.size.height), t);

   result.origin.x = CGFloatMinimum( CGFloatMinimum( p[ 0].x, p[ 1].x),
                                     CGFloatMinimum( p[ 2].x, p[ 3].x));
   result.origin.y = CGFloatMinimum( CGFloatMinimum( p[ 0].y, p[ 1].y),
                                     CGFloatMinimum( p[ 2].y, p[ 3].y));
   result.size.width  = CGFloatMaximum( CGFloatMaximum( p[ 0].x, p[ 1].x),
                                        CGFloatMaximum( p[ 2].x, p[ 3].x)) - result.origin.x;
   result.size.height = CGFloatMaximum( CGFloatMaximum( p[ 0].y, p[ 1].y),
                                        CGFloatMaximum( p[ 2].y, p[ 3].y)) - result.origin.y;

   return( result);
}


//
// Applies only the linear part (rotation/scale/skew) of the affine transform
// to a vector, ignoring the translation component. This is correct for
// transforming direction vectors, normals, or deltas.
//
static inline CGVector
   CGVectorApplyAffineTransform( CGVector v, CGAffineTransform t)
{
   return( CGVectorMake( t.a * v.dx + t.c * v.dy,
                         t.b * v.dx + t.d * v.dy));
}


// this is likely to be profitable to be inlined
static inline int   CGAffineTransformIsIdentityInline( CGAffineTransform t)
{
   return( t.a == 1.0f &&
           t.b == 0.0f &&
           t.c == 0.0f &&
           t.d == 1.0f &&
           t.tx == 0.0f &&
           t.ty == 0.0f);
}

// this is likely to be profitable to be inlined
static inline int   CGAffineTransformEqualToTransformInline( CGAffineTransform t1, CGAffineTransform t2)
{
   return(  t1.a == t2.a && 
            t1.b == t2.b &&    
            t1.c == t2.c &&    
            t1.d == t2.d &&    
            t1.tx == t2.tx &&    
            t1.ty == t2.ty);   
}


MULLE__GEOMETRY_GLOBAL
int   CGAffineTransformIsIdentity( CGAffineTransform t);

MULLE__GEOMETRY_GLOBAL
int   CGAffineTransformEqualToTransform( CGAffineTransform t1, CGAffineTransform t2);



/**
 */

/*
 * Non-inlining counterparts (except when still inlining :))
 */

//
// Not inlining makes no sense IMO for the next few functions, so they
// actually still are inlining. But in code, we don't want to think 
// about if the function does exist or not, so give them non-inlining
// names...
static inline CGAffineTransform   CGAffineTransformMakeTranslation( CGPoint t)
{
   return( CGAffineTransformMakeTranslationInline( t));
}


static inline CGAffineTransform   CGAffineTransformMakeScale( CGVector s)
{
   return( CGAffineTransformMakeScaleInline( s));
}


static inline CGAffineTransform   CGAffineTransformMakeIdentity( void)
{
   return( CGAffineTransformMakeIdentityInline());
}


static inline CGAffineTransform   CGAffineTransformMake( CGFloat a,
                                                         CGFloat b,
                                                         CGFloat c,
                                                         CGFloat d,
                                                         CGFloat tx,
                                                         CGFloat ty)
{
   return( CGAffineTransformMakeInline( a, b, c, d, tx, ty));
}


// now truely non-inlining functions, where it makes sense (IMO)

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformConcat( CGAffineTransform t2, CGAffineTransform t1);

// rotation is usally 0 to +1, but can be anything
MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformMakeRotationRadians( CGFloat radians);

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformRotateRadians( CGAffineTransform t, CGFloat radians);

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformInvert( CGAffineTransform t);

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformScale( CGAffineTransform t, CGVector s);

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformTranslate( CGAffineTransform t, CGPoint point);

MULLE__GEOMETRY_GLOBAL
CGPoint             CGPointApplyAffineTransform( CGPoint point, CGAffineTransform t);

MULLE__GEOMETRY_GLOBAL
CGSize              CGSizeApplyAffineTransform( CGSize size, CGAffineTransform t);

MULLE__GEOMETRY_GLOBAL
CGRect              CGRectApplyAffineTransform( CGRect rect, CGAffineTransform t);


static inline CGAffineTransform   CGAffineTransformMakeRotation( CARotation rotation)
{
   CGFloat   radians;

   radians = CARotationToRadiansAsRotation( rotation);
   return( CGAffineTransformMakeRotationRadians( radians));
}

static inline CGAffineTransform   CGAffineTransformRotate( CGAffineTransform t, CARotation rotation)
{
   CGFloat   radians;

   radians = CARotationToRadiansAsRotation( rotation);
   return( CGAffineTransformRotateRadians( t, radians));
}


// useful for scalings of UIViews maybe
MULLE__GEOMETRY_GLOBAL
CGRect   CGRectApplyAffineTransformAtAnchorPoint( CGRect rect,
                                                  CGAffineTransform t,
                                                  CGPoint anchorPoint);

// mulle additions
MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformMakeProjection( CGRect frame, CGRect bounds);

MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformMakeInverseProjection( CGRect frame, CGRect bounds);

// the standard rotation around a center point, translates rotates and then
// translates back
MULLE__GEOMETRY_GLOBAL
CGAffineTransform   CGAffineTransformMakeRotationAroundPoint( CGPoint center, CARotation rotation);

#if 0
CGAffineTransform
   CGAffineTransformConcatFrameAndBoundsTransform( CGAffineTransform transform,
                                                   CGRect frame,
                                                   CGRect bounds);

CGAffineTransform
   CGAffineTransformConcatFrameAndBoundsInverseTransform( CGAffineTransform transform,
                                                          CGRect frame,
                                                          CGRect bounds);
#endif


static inline CGPoint   CGPointProjectToFrame( CGPoint location,
                                                CGRect frame,
                                                CGRect bounds)
{
   CGPoint             point;
   CGAffineTransform   transform;
//   CGAffineTransform   identity;

//   identity   = CGAffineTransformMakeIdentity();
//   nvgTransformIdentity( transform);
//   transform = CGAffineTransformConcatFrameAndBoundsInverseTransform( identity, [self frame], [self bounds]);
   transform = CGAffineTransformMakeProjection( frame, bounds);
   point     = CGPointApplyAffineTransformInline( location, transform);
//   nvgTransformPoint( &translated.x, &translated.y, transform, point.x, point.y);
   return( point);
}


static inline CGPoint   CGPointProjectToBounds( CGPoint location,
                                                CGRect frame,
                                                CGRect bounds)
{
   CGPoint             point;
   CGAffineTransform   transform;

//   CGAffineTransform   identity;
//   identity   = CGAffineTransformMakeIdentity();
//   nvgTransformIdentity( transform);
   transform = CGAffineTransformMakeInverseProjection( frame, bounds);
//   transform = CGAffineTransformConcatFrameAndBoundsTransform( identity, [self frame], [self bounds]);
   point     = CGPointApplyAffineTransformInline( location, transform);
//   nvgTransformPoint( &translated.x, &translated.y, transform, point.x, point.y);
   return( point);
}


MULLE__GEOMETRY_GLOBAL
CGRect   _CGRectRotate( CGRect rect, CARotation rotation);


static inline CGRect  CGRectRotate( CGRect rect, CARotation rotation)
{
   return( rotation == 0.0f ? rect : _CGRectRotate( rect, rotation));
}


//
// Decomposition of a 2D affine transform into rotation, scale, and skew.
// The decomposition follows the QR / polar approach:
//   T = Translation * Rotation * Skew * Scale
//
typedef struct CGAffineTransformComponents
{
   CGVector     scale;      // (sx, sy) scale factors
   CARotation   rotation;   // rotation as CARotation [0, 1)
   CGFloat      skew;       // skew factor (shear along x after rotation)
   CGPoint      translation;
} CGAffineTransformComponents;


static inline CGAffineTransformComponents
   CGAffineTransformDecompose( CGAffineTransform t)
{
   CGAffineTransformComponents   result;
   CGFloat                       a, b, c, d;
   CGFloat                       sx, sy;
   CGFloat                       radians;

   a = t.a;
   b = t.b;
   c = t.c;
   d = t.d;

   // scale X = length of first column vector (a, b)
   sx = sqrtf( a * a + b * b);
   if( sx > 0.0f)
   {
      a /= sx;
      b /= sx;
   }

   // skew = dot product of first and second column (after normalizing first)
   result.skew = a * c + b * d;
   c -= result.skew * a;
   d -= result.skew * b;

   // scale Y = length of (now orthogonalized) second column
   sy = sqrtf( c * c + d * d);
   if( sy > 0.0f)
   {
      result.skew /= sy;
      c           /= sy;
      d           /= sy;
   }

   // if the determinant is negative, negate sx (convention: flip on X axis)
   if( a * d - b * c < 0.0f)
   {
      sx = -sx;
      a  = -a;
      b  = -b;
   }

   // rotation angle from the normalized first column
   radians = atan2f( b, a);

   result.scale       = CGVectorMake( sx, sy);
   result.rotation    = CARadiansAsRotationToRotation( radians);
   result.translation = CGPointMake( t.tx, t.ty);

   return( result);
}



#endif
