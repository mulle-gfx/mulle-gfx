/* Acceptance test for FEATURE-REQUEST-batch-affine-transform.md
 *
 * The batched entry point does not exist yet, so this test only reports that it
 * is dormant. When the API lands, define MULLE_GEOMETRY_HAVE_BATCH_TRANSFORM
 * (or drop the guard) and the body below becomes the acceptance test required
 * by the feature request: a batched run must be bit-identical to the per-point
 * loop, for counts that include a scalar tail.
 */
#include <mulle-geometry/mulle-geometry.h>

#include <stdio.h>


#ifdef MULLE_GEOMETRY_HAVE_BATCH_TRANSFORM

static int   same( CGPoint a, CGPoint b)
{
   return( a.x == b.x && a.y == b.y);
}


int   main( void)
{
   CGAffineTransform   t = { .a = 1.65499997f, .b = 0.25f, .c = -0.75999999f, .d = 0.5f, .tx = 3.25f, .ty = -4.5f };
   CGPoint             points[ 5];
   CGPoint             reference[ 5];
   int                 i;

   for( i = 0; i < 5; i++)
      points[ i] = CGPointMake( (CGFloat) i * 13.5f - 7.0f, (CGFloat) i * -4.25f + 3.0f);

   for( i = 0; i < 5; i++)
      reference[ i] = CGPointApplyAffineTransform( points[ i], t);

   CGAffineTransformApplyToPointsInline( t, points, 5);

   for( i = 0; i < 5; i++)
      printf( "point %d: %s\n", i, same( points[ i], reference[ i]) ? "equal" : "differs");

   return( 0);
}

#else

int   main( void)
{
   printf( "batch transform: dormant, api absent\n");
   return( 0);
}

#endif
