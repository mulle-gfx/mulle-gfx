//
//  encoding-compare-quality.c
//  mulle-bitmap
//
//  Exercises CGBitmapEncodingCompareColorQuality.
//
//  Contract: returns -1 if a carries less color information than b, 1 if more,
//  0 if equivalent. The natural metric is bytes per pixel, i.e.
//  numberOfColorComponents * sizeOfComponent. Flipping must not affect quality.
//
//  Any "WRONG" marker below is a defect.
//
#include <mulle-bitmap/mulle-bitmap.h>


struct testcase
{
   char               *aName;
   CGBitmapEncoding   a;
   char               *bName;
   CGBitmapEncoding   b;
};


static struct testcase   testcases[] =
{
   // same encoding -> equal
   { "RGBABytes",        CGBitmapEncodingRGBABytes,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   // flip must not change quality
   { "RGBABytes",        CGBitmapEncodingRGBABytes,
     "FlipYRGBABytes",   CGBitmapEncodingFlipYRGBABytes   },
   { "FlipYRGBABytes",   CGBitmapEncodingFlipYRGBABytes,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   // same component size, different channel count
   { "MonochromeBytes",  CGBitmapEncodingMonochromeBytes,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   { "RGBBytes",         CGBitmapEncodingRGBBytes,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   { "RGBABytes",        CGBitmapEncodingRGBABytes,
     "RGBBytes",         CGBitmapEncodingRGBBytes         },
   // same channel count, different component size
   { "RGBABytes",        CGBitmapEncodingRGBABytes,
     "RGBAFloats",       CGBitmapEncodingRGBAFloats       },
   { "RGBAFloats",       CGBitmapEncodingRGBAFloats,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   // differing in both, but equal bytes per pixel (1*4 vs 4*1)
   { "MonochromeFloats", CGBitmapEncodingMonochromeFloats,
     "RGBABytes",        CGBitmapEncodingRGBABytes        },
   { "RGBABytes",        CGBitmapEncodingRGBABytes,
     "MonochromeFloats", CGBitmapEncodingMonochromeFloats },
   // mono float (4) vs rgb bytes (3)
   { "MonochromeFloats", CGBitmapEncodingMonochromeFloats,
     "RGBBytes",         CGBitmapEncodingRGBBytes         }
};


//
// independent reference implementation of the documented contract
//
static int   reference_compare( CGBitmapEncoding a, CGBitmapEncoding b)
{
   size_t   aBytes;
   size_t   bBytes;

   if( CGBitmapEncodingByRemovingFlipping( a) == CGBitmapEncodingByRemovingFlipping( b))
      return( 0);

   aBytes = CGBitmapEncodingGetNumberOfColorComponents( a) *
            CGBitmapEncodingGetSizeOfComponent( a);
   bBytes = CGBitmapEncodingGetNumberOfColorComponents( b) *
            CGBitmapEncodingGetSizeOfComponent( b);

   if( aBytes < bBytes)
      return( -1);
   return( aBytes > bBytes ? 1 : 0);
}


int   main( int argc, char *argv[])
{
   struct testcase   *p;
   struct testcase   *sentinel;
   int               actual;
   int               expected;

   p        = testcases;
   sentinel = &p[ sizeof( testcases) / sizeof( testcases[ 0])];

   mulle_printf( "%-18s %-18s %4s %4s %5s   %s\n",
                 "a", "b", "a/px", "b/px", "cmp", "expected");

   while( p < sentinel)
   {
      actual   = CGBitmapEncodingCompareColorQuality( p->a, p->b);
      expected = reference_compare( p->a, p->b);

      mulle_printf( "%-18s %-18s %4lu %4lu %5d   %8d  %s\n",
                    p->aName,
                    p->bName,
                    (unsigned long) (CGBitmapEncodingGetNumberOfColorComponents( p->a) *
                                     CGBitmapEncodingGetSizeOfComponent( p->a)),
                    (unsigned long) (CGBitmapEncodingGetNumberOfColorComponents( p->b) *
                                     CGBitmapEncodingGetSizeOfComponent( p->b)),
                    actual,
                    expected,
                    actual == expected ? "ok" : "WRONG");
      ++p;
   }

   return( 0);
}
