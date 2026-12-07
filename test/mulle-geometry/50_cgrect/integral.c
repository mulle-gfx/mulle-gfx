#include <mulle-geometry/mulle-geometry.h>


#include <stdio.h>


static int   test( CGRect rect)
{
   CGRect   rect2;

   rect2 = CGRectIntegral( rect);

   if( CGRectIsNull( rect))
      return( 0);

   if( rect2.origin.x    != floorf( rect2.origin.x) ||
       rect2.origin.y    != floorf( rect2.origin.y) ||
       rect2.size.width  != floorf( rect2.size.width) ||
       rect2.size.height != floorf( rect2.size.height))
   {
      fprintf( stderr, "CGRectIntegral not integral for {%g,%g,%g,%g}\n",
                       rect.origin.x, rect.origin.y,
                       rect.size.width, rect.size.height);
      return( 1);
   }

   if( rect2.origin.x > rect.origin.x ||
       rect2.origin.y > rect.origin.y)
   {
      fprintf( stderr, "CGRectIntegral rounded origin up for {%g,%g,%g,%g}\n",
                       rect.origin.x, rect.origin.y,
                       rect.size.width, rect.size.height);
      return( 1);
   }

   if( (rect.size.width >= 0.0f && rect2.size.width < rect.size.width) ||
       (rect.size.width <  0.0f && rect2.size.width > rect.size.width) ||
       (rect.size.height >= 0.0f && rect2.size.height < rect.size.height) ||
       (rect.size.height <  0.0f && rect2.size.height > rect.size.height))
   {
      fprintf( stderr, "CGRectIntegral rounded size the wrong way for {%g,%g,%g,%g}\n",
                       rect.origin.x, rect.origin.y,
                       rect.size.width, rect.size.height);
      return( 1);
   }

   {
      CGRect   rect3;

      rect3 = CGRectIntegral( rect2);
      if( rect3.origin.x    != rect2.origin.x ||
          rect3.origin.y    != rect2.origin.y ||
          rect3.size.width  != rect2.size.width ||
          rect3.size.height != rect2.size.height)
      {
         fprintf( stderr, "CGRectIntegral not idempotent for {%g,%g,%g,%g}\n",
                          rect.origin.x, rect.origin.y,
                          rect.size.width, rect.size.height);
         return( 1);
      }
   }
   return( 0);
}


static float   plus_values[] =
{
   +0,0
   +0.001,
   +0.1,
   +0.5,
   +0.9,
   +0.999,
   +1.0
};


static float   minus_values[] =
{
   -1.0
   -0.999,
   -0.9,
   -0.5,
   -0.1,
   -0.001,
};


static float   values[] =
{
   -1.0
   -0.999,
   -0.9,
   -0.5,
   -0.1,
   -0.001,
   +0,0
   +0.001,
   +0.1,
   +0.5,
   +0.9,
   +0.999,
   +1.0
};



int   main( void)
{
   unsigned int   x_i;
   unsigned int   y_i;
   unsigned int   w_i;
   unsigned int   h_i;
   int            rval;

   rval = 0;
   for( h_i = 0; h_i < sizeof( values) / sizeof( values[ 0]); h_i++)
   {
      for( w_i = 0; w_i < sizeof( values) / sizeof( values[ 0]); w_i++)
      {
         for( y_i = 0; y_i < sizeof( minus_values) / sizeof( minus_values[ 0]); y_i++)
         {
            for( x_i = 0; x_i < sizeof( plus_values) / sizeof( plus_values[ 0]); x_i++)
            {
               rval |= test( CGRectMake( plus_values[ x_i], minus_values[ y_i], values[ w_i], values[ h_i]));
            }
         }
      }
   }
   return( rval ? 1 : 0);
}

