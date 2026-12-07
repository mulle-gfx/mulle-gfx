#include <mulle-color/mulle-color.h>

#include <math.h>
#include <stdio.h>




void   print_color_rgba( CGColor color)
{
   printf( "0x%02x%02x%02x%02x",
               (int) roundf( color.r * 255),
               (int) roundf( color.g * 255),
               (int) roundf( color.b * 255),
               (int) roundf( color.a * 255));
}


void  test_color_rgba( CGColor a, CGColor b)
{
   char     *sep = "";
   double   x;
   CGColor  c;

   print_color_rgba( a);
   printf( " -> ");
   print_color_rgba( b);
   printf( " : [");
   for( x = 0.0; x <= 1.0; x += 0.5)
   {
      c = CGColorInterpolate( a, b, x);
      printf( "%s ", sep);
      print_color_rgba( c);
      sep = ",";
   }
   printf( "]\n");
}


void   print_color_hsba( CGColor color)
{
   float  components[ 4];

   CGColorGetHSBAComponents( color, components);
   printf( "[%.2f %.2f %.2f %.2f]",
               components[ 0],
               components[ 1],
               components[ 2],
               components[ 3]);

}


void  test_color_hsba( CGColor a, CGColor b)
{
   char     *sep = "";
   double   x;
   CGColor  c;

   print_color_hsba( a);
   printf( " -> ");
   print_color_hsba( b);
   printf( " : [");
   for( x = 0.0; x <= 1.0; x += 0.5)
   {
      c = CGColorInterpolate( a, b, x);
      printf( "%s ", sep);
      print_color_hsba( c);
      sep = ",";
   }
   printf( "]\n");
}



int   main( int argc, char *argv[])
{
#if 0   
   test_color_rgba( CGColorMakeBlack(), CGColorMakeBlack());
   test_color_rgba( CGColorMakeBlack(), CGColorMakeWhite());
   test_color_rgba( CGColorMakeWhite(), CGColorMakeBlack());
   test_color_rgba( CGColorMakeWhite(), CGColorMakeWhite());

   test_color_rgba( CGColorMakeRed(),   CGColorMakeWhite());
   test_color_rgba( CGColorMakeRed(),   CGColorMakeBlack());
   test_color_rgba( CGColorMakeWhite(), CGColorMakeRed());
   test_color_rgba( CGColorMakeBlack(), CGColorMakeRed());

   // this is HSBA 0.1666 to 0.666 distance of 0.5, both fully opaque and
   // saturated, so there is no change to the hue distance (i.e. this works)
   test_color_rgba( CGColorMakeYellow(), CGColorMakeBlue());
   test_color_rgba( CGColorMakeBlue(), CGColorMakeYellow());
#endif


   // from yellow saturated to blue saturated
   test_color_hsba( CGColorMakeWithHSBA( 1.0 / 6.0f, 1.0, 1.0, 1.0),
                    CGColorMakeWithHSBA( 1.0 / 1.5f, 1.0, 1.0, 1.0));

   // from yellow half desaturated to blue saturated, we would expect that
   // the hue distance is shortened to 50%, here because gray is gray
   test_color_hsba( CGColorMakeWithHSBA( 1.0 / 6.0f, 0.5, 1.0, 1.0),
                    CGColorMakeWithHSBA( 1.0 / 1.5f, 1.0, 1.0, 1.0));
   // from blue half desaturated to yellow saturated, we would expect that
   // the hue distance is shortened to 50%, here because gray is gray
   test_color_hsba( CGColorMakeWithHSBA( 1.0 / 1.5f, 0.5, 1.0, 1.0),
                    CGColorMakeWithHSBA( 1.0 / 6.0f, 1.0, 1.0, 1.0));

   // and other way roung from saturated to desaturated
   // from yellow half desaturated to blue saturated, we would expect that
   // the hue distance is shortened to 50%, here because gray is gray
   test_color_hsba( CGColorMakeWithHSBA( 1.0 / 6.0f, 1.0, 1.0, 1.0),
                    CGColorMakeWithHSBA( 1.0 / 1.5f, 0.5, 1.0, 1.0));
   // from blue half desaturated to yellow saturated, we would expect that
   // the hue distance is shortened to 50%, here because gray is gray
   test_color_hsba( CGColorMakeWithHSBA( 1.0 / 1.5f, 1.0, 1.0, 1.0),
                    CGColorMakeWithHSBA( 1.0 / 6.0f, 0.5, 1.0, 1.0));

   return( 0);
}
