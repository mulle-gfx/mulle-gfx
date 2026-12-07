#include <mulle-geometry/mulle-geometry.h>


#include <stdio.h>

#define N_VALUES     7

static float   values[ N_VALUES] =
{
   -1.0f,
   0.0f,
   1.0f,
   -INFINITY,
   +INFINITY,
   NAN,
   -NAN
};


static int   test( int *index)
{
   CGRect   rect1;
   CGRect   rect2;
   int      expected;
   int      flag;

   rect1 = CGRectData( values[ index[ 0]], values[ index[ 1]],
                       values[ index[ 2]], values[ index[ 3]]);
   rect2 = CGRectData( values[ index[ 4]], values[ index[ 5]],
                       values[ index[ 6]], values[ index[ 7]]);

   // every value in the table has a distinct bit pattern, so the two
   // rectangles compare equal if and only if each component was made
   // from the same value
   expected = index[ 0] == index[ 4] &&
              index[ 1] == index[ 5] &&
              index[ 2] == index[ 6] &&
              index[ 3] == index[ 7];

   flag = CGRectEqualToRect( rect1, rect2);
   if( flag != expected)
   {
      fprintf( stderr, "CGRectEqualToRect returned %d instead of %d for "
                       "{%g,%g,%g,%g} vs {%g,%g,%g,%g}\n",
                       flag, expected,
                       rect1.origin.x, rect1.origin.y,
                       rect1.size.width, rect1.size.height,
                       rect2.origin.x, rect2.origin.y,
                       rect2.size.width, rect2.size.height);
      return( 1);
   }
   return( 0);
}


int   main( void)
{
   int   i[ 8];
   int   rval;

   rval = 0;
   for( i[ 7] = 0; i[ 7] < N_VALUES; i[ 7]++)
      for( i[ 6] = 0; i[ 6] < N_VALUES; i[ 6]++)
         for( i[ 5] = 0; i[ 5] < N_VALUES; i[ 5]++)
            for( i[ 4] = 0; i[ 4] < N_VALUES; i[ 4]++)
               for( i[ 3] = 0; i[ 3] < N_VALUES; i[ 3]++)
                  for( i[ 2] = 0; i[ 2] < N_VALUES; i[ 2]++)
                     for( i[ 1] = 0; i[ 1] < N_VALUES; i[ 1]++)
                        for( i[ 0] = 0; i[ 0] < N_VALUES; i[ 0]++)
                           rval |= test( i);

   return( rval ? 1 : 0);
}

