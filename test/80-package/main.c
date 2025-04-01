#include <mulle-gfx/mulle-gfx.h>


// happy if it compiles (and links)...
int   main( void)
{
   CAQuadraticBezier   quadratic;

   quadratic = CAQuadraticBezierMake( CGPointMake( 0, 0), 
                                      CGPointMake( 0.5, 0.5),
                                      CGPointMake( 1.0, 0.5),
                                      CGPointMake( 1.0, 1.0));
   MULLE_C_UNUSED( quadratic);
   return( 0);
}
