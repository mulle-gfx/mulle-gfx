#include <mulle-layout/mulle-layout.h>

#include <math.h>
#include <stdio.h>


static CGFloat   clean( CGFloat v)
{
   return( fabs( v) < 0.001 ? 0.0 : v);
}


static void   check( char *name,
                     CGRect sourceRect,
                     CARotation rotation,
                     CGRect destinationRect,
                     CGContentMode contentMode)
{
   CGPoint             expected;
   CGPoint             mapped;
   CGRect              placed;
   CGAffineTransform   transform;

   transform = CGAffineTransformMakeWithContentMode( contentMode,
                                                     sourceRect,
                                                     rotation,
                                                     destinationRect,
                                                     0);

   placed   = CGSizePlaceInRect( sourceRect.size, destinationRect, contentMode);
   expected = placed.origin;
   mapped   = CGPointApplyAffineTransformInline( sourceRect.origin, transform);

   mulle_printf( "%s mapped=%.1f,%.1f expected=%.1f,%.1f %s\n",
                 name,
                 clean( mapped.x), clean( mapped.y),
                 clean( expected.x), clean( expected.y),
                 (fabs( mapped.x - expected.x) <= 0.01 &&
                  fabs( mapped.y - expected.y) <= 0.01) ? "ok" : "BUG");
}


int   main()
{
   //
   // control: rotation with non-zero source origin, but uniform scale
   //
   check( "uniform-rotation",
          CGRectMake( 1, 0, 1, 1), CARotation90,
          CGRectMake( 0, 0, 2, 2), CGContentModeScaleToFill);

   //
   // control: non-uniform scale, but no rotation
   //
   check( "nonuniform-no-rotation",
          CGRectMake( 1, 0, 1, 1), CARotationNone,
          CGRectMake( 0, 0, 2, 1), CGContentModeScaleToFill);

   //
   // bug: rotation + non-uniform scale + non-zero source origin
   //
   check( "nonuniform-rotation",
          CGRectMake( 1, 0, 1, 1), CARotation90,
          CGRectMake( 0, 0, 2, 1), CGContentModeScaleToFill);

   return( 0);
}
