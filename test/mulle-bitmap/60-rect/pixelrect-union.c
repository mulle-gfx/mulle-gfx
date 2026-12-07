//
//  pixelrect-union.c
//  mulle-bitmap
//
//  Tests CGPixelRectUnion with various cases.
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


static void   test_union( char *label,
                           struct CGPixelRect a,
                           struct CGPixelRect b)
{
   struct CGPixelRect   result;

   result = CGPixelRectUnion( a, b);
   print_rect( label, result);
}


int   main( int argc, char *argv[])
{
   // overlapping
   test_union( "overlap",
               CGPixelRectMake( 0, 0, 10, 10),
               CGPixelRectMake( 5, 5, 10, 10));

   // contained
   test_union( "contained",
               CGPixelRectMake( 0, 0, 10, 10),
               CGPixelRectMake( 2, 2, 3, 3));

   // identical
   test_union( "identical",
               CGPixelRectMake( 1, 1, 5, 5),
               CGPixelRectMake( 1, 1, 5, 5));

   // disjoint
   test_union( "disjoint",
               CGPixelRectMake( 0, 0, 5, 5),
               CGPixelRectMake( 10, 10, 5, 5));

   // adjacent
   test_union( "adjacent",
               CGPixelRectMake( 0, 0, 5, 5),
               CGPixelRectMake( 5, 0, 5, 5));

   // commutative
   test_union( "commutative-ab",
               CGPixelRectMake( 0, 0, 10, 10),
               CGPixelRectMake( 5, 5, 10, 10));
   test_union( "commutative-ba",
               CGPixelRectMake( 5, 5, 10, 10),
               CGPixelRectMake( 0, 0, 10, 10));

   // negative origin
   test_union( "negative-origin",
               CGPixelRectMake( -5, -5, 10, 10),
               CGPixelRectMake( 0, 0, 10, 10));

   // null rect (CGPixelRectNull)
   test_union( "null-a",
               CGPixelRectNull,
               CGPixelRectMake( 0, 0, 5, 5));
   test_union( "null-b",
               CGPixelRectMake( 0, 0, 5, 5),
               CGPixelRectNull);

   return( 0);
}
