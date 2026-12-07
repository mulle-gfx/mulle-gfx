/* Regression test for BUGREPORT-size-apply-affine-transform-precision.md
 *
 * Both paths compute in CGFloat. For a translation-free transform they must
 * agree bit for bit: transforming the size must equal transforming the two
 * basis vectors and adding them, so the golden file expects "equal"
 * everywhere.
 */
#include <mulle-geometry/mulle-geometry.h>

#include <stdio.h>


static void   check( const char *name, CGAffineTransform t, CGFloat w, CGFloat h)
{
   CGSize   size;
   CGPoint  px;
   CGPoint  py;

   size = CGSizeApplyAffineTransformInline( CGSizeMake( w, h), t);
   px   = CGPointApplyAffineTransformInline( CGPointMake( w, 0), t);
   py   = CGPointApplyAffineTransformInline( CGPointMake( 0, h), t);

   if( size.width == px.x + py.x && size.height == px.y + py.y)
      printf( "%s: equal\n", name);
   else
      printf( "%s: differs (width %.9g vs %.9g)\n",
              name, (double) size.width, (double) (px.x + py.x));
}


int   main( void)
{
   CGAffineTransform   scale  = { .a = 2,             .b = 0, .c = 0,             .d = 1, .tx = 0, .ty = 0 };
   CGAffineTransform   shear1 = { .a = 1.65499997f,   .b = 0, .c = 0.75999999f,   .d = 1, .tx = 0, .ty = 0 };
   CGAffineTransform   shear2 = { .a = 1.47300005f,   .b = 0, .c = 0.257999986f,  .d = 1, .tx = 0, .ty = 0 };
   CGAffineTransform   shear3 = { .a = 1.31700003f,   .b = 0, .c = 0.115999997f,  .d = 1, .tx = 0, .ty = 0 };

   check( "scale",  scale,  10.0f,         20.0f);
   check( "shear1", shear1, 50.8600006f,   472.670013f);
   check( "shear2", shear2, 141.059998f,   169.509995f);
   check( "shear3", shear3, 427.670013f,   197.449997f);

   return( 0);
}
