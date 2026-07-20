#define _GNU_SOURCE

#include "CGColor.h"
#include "CGColorConstants.h"
#include "CGColorNames.h"

#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <assert.h>


static inline   int  dehex( char c)
{
   if( c >= 'A' && c <= 'Z')
      return( c - 'A' + 10);
   if( c >= 'a' && c <= 'z')
      return( c - 'a' + 10);
   if( c >= '0' && c <= '9')
      return( c - '0');
   return( 0);
}



// This is from mulle-geometry, should be in mulle-math, but we don't have it yet
#ifndef CA_2xPI
#define CA_2xPI   ((float) (3.141592653589793238462643383279502884L * 2.0))
#endif


//
// https://developer.mozilla.org/en-US/docs/Web/CSS/color_value
//
// returns non-normalized floats
// rgb are 0-255, alpha is normalized 0-1 (NOT MY IDEA!!)
// in rgba pass the "max" values (i.e. 255,255,255,1 for RGBA
// and 360,100,100,1 for HSLA)
static inline int  decode_hsla_array( char *s, float hsla[ 4], unsigned int n)
{
   char     *end;
   float    max[ 4];
   int      i;
   int      c;

   assert( n >= 3 && n <= 4);
   i        = 0;

   max[ 0] = 360.0;
   max[ 1] = 100.0;
   max[ 2] = 100.0;
   max[ 3] = 1.0;

   hsla[ 0] = 0.0;
   hsla[ 1] = 0.0;
   hsla[ 2] = 0.0;
   hsla[ 3] = 1.0;

   assert( *s == '(' );
   while( (c = *++s))   // use even more (((((())))))!!!
   {
      if( (c >= '0' && c <= '9') || c == '.')
      {
         hsla[ i] = strtod( s, &end);
         switch( *end)
         {
         case '%' :
            hsla[ i] = hsla[ i] / 100.0 * max[ i];
            end      = end + 1;
            break;

         case 't' :
            if( i || strncmp( end, "turn", 4))
               return( -1);
            // only for h
            hsla[ i] = fmod( hsla[ i], 1) * max[ i];  // turn must be 0-1 for now
            end      = end + 4;
            break;

         case 'd' :
            if( i || strncmp( end, "deg", 3))  // default
               return( -1);
            // only for h
            end = end + 3;
            break;

         case 'g' :
            if( i || strncmp( end, "grad", 4))
               return( -1);
            // only for h
            hsla[ i]  = (hsla[ i] / 400.0) * max[ i];
            end       = end + 4;
            break;

         case 'r' :
            if( i || strncmp( end, "rad", 3))
               return( -1);
            // only for h
            hsla[ i] = (hsla[ i] / CA_2xPI) * max[ i];
            end      = end + 3;
            break;
         }

         if( i == 0)
         {
            hsla[ i] = fmod( hsla[ i], max[ i]);
            if( hsla[ i] < 0.0)
               hsla[ i] = max[ i] - hsla[ i];
         }
         else
         {
            if( hsla[ i] < 0.0)
               hsla[ i] = 0.0;
            if( hsla[ i] > max[ i])
               hsla[ i] = max[ i];
         }

         if( ++i == n)
            return( 0);

         s = end - 1;
         continue;
      }

      if( c == ' ')
         continue;
      if( c == ',')
         continue;
      if( c == ')')
         return( 0);
      if( c == '/')
         continue;
      return( -1);
   }
   return( -1);
}


//
// returns non-normalized floats
// rgb are 0-255, alpha is normalized 0-1 (NOT MY IDEA!!)
// https://developer.mozilla.org/en-US/docs/Web/CSS/color_value
// in hsla pass the "max" values (i.e. 255,255,255,1 for RGBA
// and 360,100,100,1 for HSLA)
static inline int  decode_rgba_array( char *s, float rgba[ 4], unsigned int n)
{
   char     *end;
   float    max[ 4];
   int      i;
   int      c;

   assert( n >= 3 && n <= 4);
   i        = 0;

   max[ 0] = 255.0;
   max[ 1] = 255.0;
   max[ 2] = 255.0;
   max[ 3] = 1.0;

   rgba[ 0] = 0.0;
   rgba[ 1] = 0.0;
   rgba[ 2] = 0.0;
   rgba[ 3] = 1.0;

   assert( *s == '(' );
   while( (c = *++s))
   {
      if( (c >= '0' && c <= '9') || c == '.')
      {
         rgba[ i] = strtod( s, &end);
         switch( *end)
         {
         case '%' :
            rgba[ i] = rgba[ i] / 100.0 * max[ i];
            break;
         }

         if( rgba[ i] < 0.0)
            rgba[ i] = 0.0;
         if( rgba[ i] > max[ i])
            rgba[ i] = max[ i];

         if( ++i == n)
            return( 0);

         s = end - 1;
         continue;
      }

      if( c == ' ')
         continue;
      if( c == ',')
         continue;
      if( c == ')')
         return( 0);
      if( c == '/')
         continue;
      return( -1);
   }
   return( -1);
}


CGColor   CGColorMakeWithUTF8String( char *string)
{
   size_t          len;
   unsigned int    rgba[ 4];
   float           rgbaf[ 4];
   float           hslaf[ 4];
   unsigned char   *s;
   uint32_t        color;
   int             i;

   if( ! string)
      return( CGColorMakeWithHexColor( CGHexColorNotFound));

   len = strlen( string);

   if( *string == '#')
   {
      rgba[ 3] = 255;

      s = (unsigned char *) &string[ 1];
      --len;

      switch( len)
      {
      case 4:
         rgba[ 3] = dehex( s[ 3]) << 4;
         // fallthru
      case 3:
         rgba[ 0] = dehex( s[ 0]) << 4;
         rgba[ 1] = dehex( s[ 1]) << 4;
         rgba[ 2] = dehex( s[ 2]) << 4;
         break;

      case 8  :
         rgba[ 3] = (dehex( s[ 6]) << 4) + dehex( s[ 7]);
         // fallthru
      case 6  :
         rgba[ 0] = (dehex( s[ 0]) << 4) + dehex( s[ 0]);
         rgba[ 1] = (dehex( s[ 2]) << 4) + dehex( s[ 2]);
         rgba[ 2] = (dehex( s[ 4]) << 4) + dehex( s[ 4]);
         break;

      default :
         return( CGColorMakeWithHexColor( 0));
      }
      return( CGColorMakeWithRGBA( rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]));
   }

   // look for rgb/rgba
   if( *string == 'r')
   {
      if( ! strncmp( string, "rgb", 3))
      {
         i = 3;
         if( string[ i] == 'a')
            ++i;
         if( string[ i] == '(')
         {
            if( decode_rgba_array( &string[ i], rgbaf, i))
               return( CGColorMakeWithHexColor( 0));

            return( CGColorMakeWithRGBA( rgbaf[ 0] / 255.0,
                                         rgbaf[ 1] / 255.0,
                                         rgbaf[ 2] / 255.0,
                                         rgbaf[ 3]));
         }
      }
   }

   if( *string == 'h')
   {
      if( ! strncmp( string, "hsl", 3))
      {
         i = 3;
         if( string[ i] == 'a')
            ++i;
         if( string[ i] == '(')
         {
            if( decode_hsla_array( &string[ i], hslaf, i))
               return( CGColorMakeWithHexColor( 0));

            hslaf[ 0] /= 360.0;
            hslaf[ 1] /= 100.0;
            hslaf[ 2] /= 100.0;
            return( CGColorMakeWithHSLAComponents( hslaf));
         }
      }
   }

   color = CGHexColorMakeWithCommonName( string);
   return( CGColorMakeWithHexColor( color));
}


char   *CGColorGetCommonName( CGColor color)
{
   CGHexColor    hexColor;

   hexColor = CGHexColorMakeWithColor( color);
   return( CGHexColorGetCommonName( hexColor));

}
