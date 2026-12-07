#include <mulle-color/mulle-color.h>

#include <math.h>
#include <stdio.h>


static int  approx( float a, float b, float eps)
{
   return( fabsf( a - b) < eps);
}


int   main( int argc, char *argv[])
{
   CGColor   col;
   float     lab[ 4];
   float     cr;

   // --- sRGB transfer round-trip ---
   {
      float   vals[] = { 0.0f, 0.01f, 0.04045f, 0.1f, 0.5f, 0.75f, 1.0f };
      int     i;

      for( i = 0; i < 7; i++)
      {
         float  lin  = CGColorComponentGetLinear( vals[ i]);
         float  back = CGColorComponentMakeWithLinear( lin);
         printf( "sRGB roundtrip %.4f -> %.4f -> %.4f\n", vals[ i], lin, back);
      }
   }

   // --- Luminance ---
   printf( "luminance(black)=%.4f\n", CGColorGetLuminance( CGColorMakeWithGray( 0.0f)));
   printf( "luminance(white)=%.4f\n", CGColorGetLuminance( CGColorMakeWithGray( 1.0f)));
   printf( "luminance(0.5 gray)=%.4f\n", CGColorGetLuminance( CGColorMakeWithGray( 0.5f)));

   // --- Contrast ratio ---
   cr = CGColorGetContrastRatio( CGColorMakeWithGray( 0.0f), CGColorMakeWithGray( 1.0f));
   printf( "contrast black/white=%.1f\n", cr);

   // --- SuggestTextColor ---
   col = CGColorSuggestTextColor( CGColorMakeWithGray( 0.3f));
   printf( "text for gray 0.3: %s\n", col.r > 0.5f ? "white" : "black");
   col = CGColorSuggestTextColor( CGColorMakeWithGray( 0.7f));
   printf( "text for gray 0.7: %s\n", col.r > 0.5f ? "white" : "black");

   // --- OKLab ---
   CGColorGetOKLabComponents( CGColorMakeWithRGB( 1, 0, 0), lab);
   printf( "OKLab(red) L=%.4f a=%.4f b=%.4f\n", lab[ 0], lab[ 1], lab[ 2]);
   CGColorGetOKLabComponents( CGColorMakeWithGray( 0.5f), lab);
   printf( "OKLab(0.5 gray) L=%.4f a=%.4f b=%.4f\n", lab[ 0], lab[ 1], lab[ 2]);

   // --- OKLab round-trip ---
   {
      CGColor  orig = CGColorMakeWithRGB( 0.8f, 0.2f, 0.4f);
      float    lab2[ 4];
      CGColor  back;

      CGColorGetOKLabComponents( orig, lab2);
      back = CGColorMakeWithOKLabComponents( lab2);
      printf( "OKLab roundtrip (%.3f,%.3f,%.3f) -> (%.3f,%.3f,%.3f)\n",
              orig.r, orig.g, orig.b, back.r, back.g, back.b);
   }

   // --- EnsureContrast ---
   {
      CGColor  fg, bg, r;

      fg = CGColorMakeWithGray( 0.55f);
      bg = CGColorMakeWithGray( 0.50f);
      r  = CGColorEnsureContrastWithColor( fg, bg);
      printf( "contrast 0.55 vs 0.50: adjusted=%d\n", ! CGColorEqualToColor( r, fg));

      fg = CGColorMakeWithGray( 0.9f);
      bg = CGColorMakeWithGray( 0.1f);
      r  = CGColorEnsureContrastWithColor( fg, bg);
      printf( "contrast 0.90 vs 0.10: unchanged=%d\n", CGColorEqualToColor( r, fg));
   }

   return( 0);
}
