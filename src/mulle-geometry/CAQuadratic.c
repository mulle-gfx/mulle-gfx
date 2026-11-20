//
//  CAQuadratic.c
//  mulle-geometry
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
#include "CAQuadratic.h"


CGPoint   CAQuadraticBezierGetPoint( CAQuadraticBezier *b, CGFloat t)
{
   CGPoint   curvePoint;

   curvePoint.x = CAQuadraticGetValue( &b->x, t);
   curvePoint.y = CAQuadraticGetValue( &b->y, t);

   return( curvePoint);
}


//
// De Casteljau split at parameter t.
//
void   CAQuadraticBezierSplit( CAQuadraticBezier *b, CGFloat t,
                               CAQuadraticBezier *left,
                               CAQuadraticBezier *right)
{
   CGFloat   p0x, p1x, p2x;
   CGFloat   p0y, p1y, p2y;
   CGFloat   q0x, q1x;
   CGFloat   q0y, q1y;
   CGFloat   sx, sy;

   assert( b);

   p0x = b->x.value[0]; p0y = b->y.value[0];
   p1x = b->x.value[1]; p1y = b->y.value[1];
   p2x = b->x.value[2]; p2y = b->y.value[2];

   // first level lerps
   q0x = p0x + (p1x - p0x) * t;   q0y = p0y + (p1y - p0y) * t;
   q1x = p1x + (p2x - p1x) * t;   q1y = p1y + (p2y - p1y) * t;

   // second level lerp - the split point
   sx  = q0x + (q1x - q0x) * t;   sy  = q0y + (q1y - q0y) * t;

   if( left)
   {
      left->x = CAQuadraticMake( p0x, q0x, sx);
      left->y = CAQuadraticMake( p0y, q0y, sy);
   }
   if( right)
   {
      right->x = CAQuadraticMake( sx, q1x, p2x);
      right->y = CAQuadraticMake( sy, q1y, p2y);
   }
}
