/* Regression test for BUGREPORT-cgrectrotate-pivot.md
 *
 * CGRectRotate must rotate about the rect's own centre, so the centre of the
 * result is the centre of the input, a square survives a quarter turn
 * unchanged, and a non-square rect swaps width and height while holding its
 * centre. Rotating about the negated centre instead displaces every result by
 * 2 * (R(c) - c), which is zero for a rect centred on the origin - hence the
 * far-from-origin case below.
 */
#include <mulle-geometry/mulle-geometry.h>

#include <stdio.h>


static void   show( const char *name, CGRect rect, CARotation rotation)
{
   CGRect    rotated;
   CGPoint   center;
   CGPoint   rotatedCenter;

   rotated       = CGRectRotate( rect, rotation);
   center        = CGRectGetCenterPoint( rect);
   rotatedCenter = CGRectGetCenterPoint( rotated);

   printf( "%-13s rot=%.2f  (%.2f,%.2f,%.2f,%.2f) -> (%.2f,%.2f,%.2f,%.2f)"
           "  centre (%.2f,%.2f) -> (%.2f,%.2f)\n",
           name, (double) rotation,
           (double) rect.origin.x, (double) rect.origin.y,
           (double) rect.size.width, (double) rect.size.height,
           (double) rotated.origin.x, (double) rotated.origin.y,
           (double) rotated.size.width, (double) rotated.size.height,
           (double) center.x, (double) center.y,
           (double) rotatedCenter.x, (double) rotatedCenter.y);
}


static int   rect_equal( CGRect a, CGRect b)
{
   return( a.origin.x == b.origin.x && a.origin.y == b.origin.y &&
           a.size.width == b.size.width && a.size.height == b.size.height);
}


// whole turns must be bit exact, not exact to within 1.7e-07
static void   exact( const char *name, CGRect rect, CARotation rotation)
{
   CGRect   rotated;

   rotated = CGRectRotate( rect, rotation);
   printf( "%-13s rot=%.2f  %s  (%.9g,%.9g,%.9g,%.9g)\n",
           name, (double) rotation,
           rect_equal( rotated, rect) ? "same" : "moved",
           (double) rotated.origin.x, (double) rotated.origin.y,
           (double) rotated.size.width, (double) rotated.size.height);
}


int   main( void)
{
   show( "square 0",      CGRectMake( 0, 0, 4, 4),      0.0f);
   show( "square 90",     CGRectMake( 0, 0, 4, 4),      0.25f);
   show( "square 180",    CGRectMake( 0, 0, 4, 4),      0.5f);
   show( "square 270",    CGRectMake( 0, 0, 4, 4),      0.75f);

   printf( "\n");

   show( "rect 90",       CGRectMake( 1, 2, 3, 4),      0.25f);
   show( "rect 180",      CGRectMake( 1, 2, 3, 4),      0.5f);
   show( "rect 270",      CGRectMake( 1, 2, 3, 4),      0.75f);

   printf( "\n");

   // far from the origin: a negated-centre pivot would be 600 points off
   show( "far 90",        CGRectMake( 100, 100, 100, 100), 0.25f);

   // centred on the origin: both pivot orders are the same matrix here,
   // so this case documents the blind spot, not the fix
   show( "origin-centred", CGRectMake( -2, -2, 4, 4),   0.25f);

   printf( "\n");

   // whole turns: the rotation matrix snaps to an exact quarter turn, so these
   // must come back unchanged instead of 1e-07 off
   exact( "rect 0",       CGRectMake( 1, 2, 3, 4),       0.0f);
   exact( "rect 1",       CGRectMake( 1, 2, 3, 4),       1.0f);
   exact( "rect 2",       CGRectMake( 1, 2, 3, 4),       2.0f);
   exact( "rect -1",      CGRectMake( 1, 2, 3, 4),      -1.0f);
   exact( "rect 1.5",     CGRectMake( 1, 2, 3, 4),       1.5f);
   exact( "square 180",   CGRectMake( 0, 0, 4, 4),       0.5f);

   return( 0);
}
