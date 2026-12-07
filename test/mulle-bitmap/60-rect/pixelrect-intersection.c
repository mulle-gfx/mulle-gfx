//
//  pixelrect-intersection.c
//  mulle-bitmap
//
//  Tests CGPixelRectIntersection with various cases.
//
#include <mulle-bitmap/mulle-bitmap.h>


static void   print_rect( char *label, struct CGPixelRect r)
{
   if( r.origin.x == NSIntegerMin && r.origin.y == NSIntegerMin)
      mulle_printf( "%-24s: null\n", label);
   else
      mulle_printf( "%-24s: (%ld,%ld %ldx%ld)\n", label,
                    (long) r.origin.x, (long) r.origin.y,
                    (long) r.size.width, (long) r.size.height);
}


static void   test_intersection( char *label,
                                 struct CGPixelRect a,
                                 struct CGPixelRect b)
{
   struct CGPixelRect   result;

   result = CGPixelRectIntersection( a, b);
   print_rect( label, result);
}


int   main( int argc, char *argv[])
{
   // overlapping
   test_intersection( "overlap",
                      CGPixelRectMake( 0, 0, 10, 10),
                      CGPixelRectMake( 5, 5, 10, 10));

   // contained
   test_intersection( "contained",
                      CGPixelRectMake( 0, 0, 10, 10),
                      CGPixelRectMake( 2, 2, 3, 3));

   // identical
   test_intersection( "identical",
                      CGPixelRectMake( 1, 1, 5, 5),
                      CGPixelRectMake( 1, 1, 5, 5));

   // disjoint horizontal
   test_intersection( "disjoint-h",
                      CGPixelRectMake( 0, 0, 5, 5),
                      CGPixelRectMake( 10, 0, 5, 5));

   // disjoint vertical
   test_intersection( "disjoint-v",
                      CGPixelRectMake( 0, 0, 5, 5),
                      CGPixelRectMake( 0, 10, 5, 5));

   // edge-touching horizontal (share x=5 edge)
   test_intersection( "edge-touch-h",
                      CGPixelRectMake( 0, 0, 5, 5),
                      CGPixelRectMake( 5, 0, 5, 5));

   // edge-touching vertical (share y=5 edge)
   test_intersection( "edge-touch-v",
                      CGPixelRectMake( 0, 0, 5, 5),
                      CGPixelRectMake( 0, 5, 5, 5));

   // one-pixel overlap
   test_intersection( "1px-overlap",
                      CGPixelRectMake( 0, 0, 5, 5),
                      CGPixelRectMake( 4, 4, 5, 5));

   // commutative check
   test_intersection( "commutative-ab",
                      CGPixelRectMake( 0, 0, 10, 10),
                      CGPixelRectMake( 5, 5, 10, 10));
   test_intersection( "commutative-ba",
                      CGPixelRectMake( 5, 5, 10, 10),
                      CGPixelRectMake( 0, 0, 10, 10));

   // negative origin
   test_intersection( "negative-origin",
                      CGPixelRectMake( -5, -5, 10, 10),
                      CGPixelRectMake( 0, 0, 10, 10));

   // null rect
   test_intersection( "null-a",
                      CGPixelRectNull,
                      CGPixelRectMake( 0, 0, 5, 5));

   return( 0);
}
