#include <mulle-color/mulle-color.h>

#include <math.h>
#include <stdio.h>


int   main( int argc, char *argv[])
{
   CGColor   col;

   // --- #rgb short form ---
   col = CGColorMakeWithUTF8String( "#fff");
   printf( "#fff -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   col = CGColorMakeWithUTF8String( "#000");
   printf( "#000 -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   // --- #rgba short form ---
   col = CGColorMakeWithUTF8String( "#f008");
   printf( "#f008 -> %.4f %.4f %.4f %.4f\n", col.r, col.g, col.b, col.a);

   // --- #rrggbb long form ---
   col = CGColorMakeWithUTF8String( "#ff0000");
   printf( "#ff0000 -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   col = CGColorMakeWithUTF8String( "#123456");
   printf( "#123456 -> %.4f %.4f %.4f %.4f\n", col.r, col.g, col.b, col.a);

   // --- #rrggbbaa ---
   col = CGColorMakeWithUTF8String( "#12345680");
   printf( "#12345680 -> %.4f %.4f %.4f %.4f\n", col.r, col.g, col.b, col.a);

   // --- rgb() ---
   col = CGColorMakeWithUTF8String( "rgb(255,128,0)");
   printf( "rgb(255,128,0) -> %.4f %.4f %.4f %.4f\n", col.r, col.g, col.b, col.a);

   // --- rgb() with percent ---
   col = CGColorMakeWithUTF8String( "rgb(50%,50%,50%)");
   printf( "rgb(50%%,50%%,50%%) -> %.4f %.4f %.4f %.4f\n", col.r, col.g, col.b, col.a);

   // --- hsl() ---
   col = CGColorMakeWithUTF8String( "hsl(0, 100%, 50%)");
   printf( "hsl(0,100%%,50%%) -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   col = CGColorMakeWithUTF8String( "hsl(120, 100%, 50%)");
   printf( "hsl(120,100%%,50%%) -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   // --- named color ---
   col = CGColorMakeWithUTF8String( "red");
   printf( "red -> %.2f %.2f %.2f %.2f\n", col.r, col.g, col.b, col.a);

   // --- round trip: color -> hex -> string -> color ---
   {
      CGColor     orig = CGColorMakeWithRGB( 0.5f, 0.25f, 0.75f);
      CGHexColor  hex  = CGColorGetHexColor( orig);
      char        buf[ 10];
      CGColor     back;

      snprintf( buf, sizeof( buf), "#%08x", (unsigned) hex);
      back = CGColorMakeWithUTF8String( buf);
      printf( "roundtrip %.3f,%.3f,%.3f -> %.3f,%.3f,%.3f\n",
              orig.r, orig.g, orig.b, back.r, back.g, back.b);
   }

   return( 0);
}
