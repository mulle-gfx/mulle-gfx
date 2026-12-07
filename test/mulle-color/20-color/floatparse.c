#include <mulle-color/mulle-color.h>

#include <stdio.h>
#include <math.h>


int   main( int argc, char *argv[])
{
   CGColor   col;

   // leading dot (0.5 as .5)
   col = CGColorMakeWithUTF8String( "rgb(.5,0,0)");
   printf( "rgb(.5,0,0) r=%.4f\n", col.r);

   // negative hue wraps (CSS allows negative hue)
   col = CGColorMakeWithUTF8String( "hsl(-120, 100%, 50%)");
   printf( "hsl(-120,100%%,50%%) -> %.2f %.2f %.2f\n", col.r, col.g, col.b);

   // positive sign
   col = CGColorMakeWithUTF8String( "rgb(+128,+64,+32)");
   printf( "rgb(+128,+64,+32) -> %.4f %.4f %.4f\n", col.r, col.g, col.b);

   // exponent (CSS Syntax Level 3)
   col = CGColorMakeWithUTF8String( "rgb(1e2, 2e1, 5e0)");
   printf( "rgb(1e2,2e1,5e0) -> %.4f %.4f %.4f\n", col.r, col.g, col.b);

   // fractional with exponent
   col = CGColorMakeWithUTF8String( "rgb(2.55e2, 0, 0)");
   printf( "rgb(2.55e2,0,0) r=%.4f\n", col.r);

   // negative exponent
   col = CGColorMakeWithUTF8String( "rgb(1e-1, 0, 0)");
   printf( "rgb(1e-1,0,0) r=%.4f\n", col.r);

   // hsla with fractional alpha
   col = CGColorMakeWithUTF8String( "hsla(0, 100%, 50%, 0.5)");
   printf( "hsla(0,100%%,50%%,0.5) -> %.2f %.2f %.2f a=%.2f\n", col.r, col.g, col.b, col.a);

   // decimal degrees
   col = CGColorMakeWithUTF8String( "hsl(59.9, 100%, 50%)");
   printf( "hsl(59.9,100%%,50%%) -> %.2f %.2f %.2f\n", col.r, col.g, col.b);

   return( 0);
}
