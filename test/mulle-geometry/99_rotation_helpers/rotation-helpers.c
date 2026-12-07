//
// Check that the quarter-turn snap in the rotation matrix keeps the sibling
// entry points honest: CGAffineTransformRotateInline (and the radians variant)
// and the CAPolarPoint rotation helpers, which do not use the matrix at all.
//
#include <mulle-geometry/mulle-geometry.h>

#include <stdio.h>
#include <math.h>


static int   failures;


static CGAffineTransform   quarter_matrix( int index)
{
   CGAffineTransform   t;

   index %= 4;
   if( index < 0)
      index += 4;

   switch( index)
   {
   case 1  :  t.a =  0.0f; t.b =  1.0f; break;
   case 2  :  t.a = -1.0f; t.b =  0.0f; break;
   case 3  :  t.a =  0.0f; t.b = -1.0f; break;
   default :  t.a =  1.0f; t.b =  0.0f; break;
   }
   t.c  = -t.b;
   t.d  =  t.a;
   t.tx =  0.0f;
   t.ty =  0.0f;
   return( t);
}


static void   show( char *name, CGAffineTransform t, CGAffineTransform expect)
{
   int   ok;

   ok = t.a == expect.a && t.b == expect.b && t.c == expect.c &&
        t.d == expect.d && t.tx == expect.tx && t.ty == expect.ty;
   if( ! ok)
      ++failures;

   printf( "%-24s a %+.9g b %+.9g c %+.9g d %+.9g tx %+.9g ty %+.9g  %s\n",
           name, t.a, t.b, t.c, t.d, t.tx, t.ty, ok ? "exact" : "MISMATCH");
}


static void   show_polar( char *name, CAPolarPoint v, CGFloat x, CGFloat y)
{
   int       ok;
   CGPoint   p;

   p  = CGPointMakeWithPolarPoint( v);
   ok = fabsf( p.x - x) <= 1e-5f && fabsf( p.y - y) <= 1e-5f;
   if( ! ok)
      ++failures;

   printf( "%-24s radians %+.9g point %+.9g %+.9g  %s\n",
           name, v.radians, p.x, p.y, ok ? "ok" : "FAIL");
}


static void   show_point( char *name, CGPoint p, CGFloat x, CGFloat y)
{
   int   ok;

   ok = fabsf( p.x - x) <= 1e-5f && fabsf( p.y - y) <= 1e-5f;
   if( ! ok)
      ++failures;

   printf( "%-24s point %+.9g %+.9g  %s\n", name, p.x, p.y, ok ? "ok" : "FAIL");
}


int   main( int argc, char *argv[])
{
   CGAffineTransform   t, e, id;
   CAPolarPoint        p, q;
   CGPoint             pt;
   CGFloat             px, py;

   printf( "-- CGAffineTransformMakeRotationInline\n");
   show( "rot 0",     CGAffineTransformMakeRotationInline(  0.0f),  quarter_matrix( 0));
   show( "rot 0.25",  CGAffineTransformMakeRotationInline(  0.25f), quarter_matrix( 1));
   show( "rot 0.5",   CGAffineTransformMakeRotationInline(  0.5f),  quarter_matrix( 2));
   show( "rot 0.75",  CGAffineTransformMakeRotationInline(  0.75f), quarter_matrix( 3));
   show( "rot 1",     CGAffineTransformMakeRotationInline(  1.0f),  quarter_matrix( 0));
   show( "rot 1.5",   CGAffineTransformMakeRotationInline(  1.5f),  quarter_matrix( 2));
   show( "rot -0.25", CGAffineTransformMakeRotationInline( -0.25f), quarter_matrix( 3));
   show( "rot -1",    CGAffineTransformMakeRotationInline( -1.0f),  quarter_matrix( 0));

   // an eighth turn is nowhere near a quarter turn, so this must still be
   // computed, not snapped
   t = CGAffineTransformMakeRotationInline( 0.125f);
   if( t.a == 1.0f || t.b == 0.0f)
      ++failures;
   printf( "%-24s a %+.9g b %+.9g  %s\n", "rot 0.125", t.a, t.b,
           (t.a == 1.0f || t.b == 0.0f) ? "FAIL (snapped)" : "ok (computed)");

   printf( "\n-- CGAffineTransformRotateInline on (2 3 5 7 11 13)\n");
   t.a  = 2.0f; t.b  = 3.0f; t.c  = 5.0f; t.d  = 7.0f;
   t.tx = 11.0f; t.ty = 13.0f;

   show( "rot 0",   CGAffineTransformRotateInline( t,  0.0f),  t);
   show( "rot 1",   CGAffineTransformRotateInline( t,  1.0f),  t);
   show( "rot -1",  CGAffineTransformRotateInline( t, -1.0f),  t);

   // a half turn negates the linear part, the translation is untouched
   e = t;
   e.a  = -2.0f; e.b  = -3.0f; e.c  = -5.0f; e.d  = -7.0f;
   show( "rot 0.5", CGAffineTransformRotateInline( t,  0.5f),  e);

   e = t;
   e.a  =  5.0f; e.b  =  7.0f; e.c  = -2.0f; e.d  = -3.0f;
   show( "rot 0.25", CGAffineTransformRotateInline( t, 0.25f), e);

   e.a  = -5.0f; e.b  = -7.0f; e.c  =  2.0f; e.d  =  3.0f;
   show( "rot 0.75", CGAffineTransformRotateInline( t, 0.75f), e);

   printf( "\n-- CGAffineTransformRotateRadiansInline\n");
   id   = quarter_matrix( 0);
   id.c = 0.0f;   // keep -0 out of the input

   show( "radians 0",         CGAffineTransformRotateRadiansInline( id,  0.0f),           quarter_matrix( 0));
   show( "radians PI/2",      CGAffineTransformRotateRadiansInline( id,  M_PI_2f),        quarter_matrix( 1));
   show( "radians PI",        CGAffineTransformRotateRadiansInline( id,  2.0f * M_PI_2f), quarter_matrix( 2));
   show( "radians 3PI/2",     CGAffineTransformRotateRadiansInline( id,  3.0f * M_PI_2f), quarter_matrix( 3));
   show( "radians 2PI",       CGAffineTransformRotateRadiansInline( id,  4.0f * M_PI_2f), quarter_matrix( 0));
   show( "radians -PI/2",     CGAffineTransformRotateRadiansInline( id, -M_PI_2f),        quarter_matrix( 3));
   show( "radians PI/2-5e-7", CGAffineTransformRotateRadiansInline( id,  M_PI_2f - 5e-7f), quarter_matrix( 1));

   // just outside the 1e-6 tolerance: must be computed, not snapped
   t = CGAffineTransformRotateRadiansInline( id, M_PI_2f + 4e-6f);
   if( t.a == 0.0f)
      ++failures;
   printf( "%-24s a %+.9g b %+.9g  %s\n", "radians PI/2+4e-6", t.a, t.b,
           t.a == 0.0f ? "FAIL (snapped)" : "ok (computed)");

   printf( "\n-- CAPolarPointMakeWithRotation( 10, rotation)\n");
   show_polar( "rot 0",     CAPolarPointMakeWithRotation( 10.0f,   0.0f),    0.0f, -10.0f);
   show_polar( "rot 0.25",  CAPolarPointMakeWithRotation( 10.0f,   0.25f),  10.0f,   0.0f);
   show_polar( "rot 0.5",   CAPolarPointMakeWithRotation( 10.0f,   0.5f),    0.0f,  10.0f);
   show_polar( "rot 0.75",  CAPolarPointMakeWithRotation( 10.0f,   0.75f), -10.0f,   0.0f);
   show_polar( "rot 1",     CAPolarPointMakeWithRotation( 10.0f,   1.0f),    0.0f, -10.0f);
   show_polar( "rot -0.25", CAPolarPointMakeWithRotation( 10.0f,  -0.25f), -10.0f,   0.0f);

   printf( "\n-- CAPolarPointAddRadians / SubtractRotation\n");
   p  = CAPolarPointMakeWithRotation( 10.0f, 0.125f);
   pt = CGPointMakeWithPolarPoint( p);
   px = pt.x;
   py = pt.y;
   q  = CAPolarPointSubtractRotation( CAPolarPointAddRadians( p, M_PI_2f), 0.25f);
   pt = CGPointMakeWithPolarPoint( q);
   show_point( "plus/minus 0.25", pt, px, py);

   p  = CAPolarPointMakeWithRotation( 10.0f, 0.0f);
   pt = CGPointMakeWithPolarPoint( p);
   px = pt.x;
   py = pt.y;
   q  = CAPolarPointAddRadians( p, 4.0f * M_PI_2f);
   pt = CGPointMakeWithPolarPoint( q);
   show_point( "add full turn", pt, px, py);
   printf( "%-24s radians %+.9g (%+.9g)  expected 2PI\n",
           "add full turn", q.radians, q.radians - p.radians);

   printf( "\n%d failures\n", failures);
   return( failures ? 1 : 0);
}
