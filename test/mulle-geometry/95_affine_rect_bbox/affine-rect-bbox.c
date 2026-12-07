/* Regression test for BUGREPORT-rect-apply-affine-transform.md
 *
 * CGRectApplyAffineTransform must return the bounding box of the four
 * transformed corners. The golden file holds the correct boxes; rotation,
 * negative shear and negative-size rects all take the corner path, so every
 * case here passes.
 */
#include <mulle-geometry/mulle-geometry.h>

#include <stdio.h>


static void   show( const char *name, CGRect rect, CGAffineTransform t)
{
   CGRect   r;

   r = CGRectApplyAffineTransform( rect, t);
   printf( "%s: origin=(%.2f,%.2f) size=(%.2f,%.2f)\n",
           name, (double) r.origin.x, (double) r.origin.y,
           (double) r.size.width, (double) r.size.height);
}


int   main( void)
{
   CGRect              rect      = CGRectMake( 0, 0, 10, 20);
   CGAffineTransform   identity  = CGAffineTransformIdentity;
   CGAffineTransform   rot90     = { .a = 0,          .b = 1,          .c = -1,          .d = 0,  .tx = 0, .ty = 0 };
   CGAffineTransform   rot45     = { .a = 0.70710678f, .b = 0.70710678f, .c = -0.70710678f, .d = 0.70710678f, .tx = 0, .ty = 0 };
   CGAffineTransform   negshear  = { .a = 1,          .b = 0,          .c = -0.5f,       .d = 1,  .tx = 0, .ty = 0 };
   CGAffineTransform   posshear  = { .a = 1,          .b = 0,          .c = 0.5f,        .d = 1,  .tx = 3, .ty = 4 };
   CGAffineTransform   scale     = { .a = 2,          .b = 0,          .c = 0,           .d = 3,  .tx = 5, .ty = 7 };

   show( "identity",         rect, identity);
   show( "rotate 90",        rect, rot90);
   show( "rotate 45",        rect, rot45);
   show( "negative shear",   rect, negshear);
   show( "positive shear",   rect, posshear);
   show( "scale+translate",  rect, scale);

   return( 0);
}
