#define _GNU_SOURCE

#include "CGColor.h"
#include "CGColorDiff.h"


CGColor   CGColorAddDiff( CGColor color, CGColorDiff diff)
{
   float   hsba[ 4];

   CGColorGetHSBAComponents( color, hsba);

   hsba[ 0] += diff.v[ 0];
   hsba[ 1] += diff.v[ 1];
   hsba[ 2] += diff.v[ 2];
   hsba[ 3] += diff.v[ 3];

   return( CGColorMakeWithHSBAComponents( hsba));
}



#ifndef CAInterpolateAdditive
# define CAInterpolateAdditive( start, end, x) \
   ( (x) * ((end) - (start)) )
#endif 


#ifndef CAInterpolate
#define  CAInterpolate( start, end, x)  \
   ( (start) + CAInterpolateAdditive( start, end, x) )
#endif


CGColor   CGColorMakeWithInterpolatedHSBAComponents( float hsba_start[ 4],
                                                     float hsba_end[ 4],
                                                     double x)
{
   float   hsba[ 4];

   assert( x >= 0 && x <= 1.0);

   hsba[ 0] = CAInterpolate( hsba_start[ 0], hsba_end[ 0], x);
   hsba[ 1] = CAInterpolate( hsba_start[ 1], hsba_end[ 1], x);
   hsba[ 2] = CAInterpolate( hsba_start[ 2], hsba_end[ 2], x);
   hsba[ 3] = CAInterpolate( hsba_start[ 3], hsba_end[ 3], x);

   return( CGColorMakeWithHSBA( hsba[ 0], hsba[ 1], hsba[ 2], hsba[ 3]));
}


CGColor   CGColorInterpolate( CGColor start, CGColor end, double x)
{
   float  startHSBA[ 4];
   float  endHSBA[ 4];

   MULLE_C_ASSERT( sizeof( float) == sizeof( float));

   CGColorGetHSBAComponents( start, startHSBA);
   CGColorGetHSBAComponents( end, endHSBA);

   if( x > 0.0 && x < 1.0)
      CGHSBAComponentsPrepareForInterpolation( startHSBA, endHSBA);
   else
      if( x < 0.0)
         x = 0.0;
      else
         if( x > 1.0)
            x = 1.0;

   return( CGColorMakeWithInterpolatedHSBAComponents( startHSBA, endHSBA, x));
}


CGColorDiff   CGColorInterpolateAdditive( CGColor start, CGColor end, double x)
{
   float         startHSBA[ 4];
   float         endHSBA[ 4];
   CGColorDiff   diff;

   CGColorGetHSBAComponents( start, startHSBA);
   CGColorGetHSBAComponents( end, endHSBA);

   if( x > 0.0 && x < 1.0)
      CGHSBAComponentsPrepareForInterpolation( startHSBA, endHSBA);
   else
      if( x < 0.0)
         x = 0.0;
      else
         if( x > 1.0)
            x = 1.0;

   diff.v[ 0] = CAInterpolateAdditive( startHSBA[ 0], endHSBA[ 0], x);
   diff.v[ 1] = CAInterpolateAdditive( startHSBA[ 1], endHSBA[ 1], x);
   diff.v[ 2] = CAInterpolateAdditive( startHSBA[ 2], endHSBA[ 2], x);
   diff.v[ 3] = CAInterpolateAdditive( startHSBA[ 3], endHSBA[ 3], x);

   return( diff);
}