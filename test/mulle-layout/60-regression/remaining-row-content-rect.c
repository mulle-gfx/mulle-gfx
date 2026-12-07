#include <mulle-layout/mulle-layout.h>

#include <stdio.h>


int   main()
{
   struct MulleLayout   layout;
   CGRect               remaining;
   CGRect               row;

   //
   // Complete a 20px high row and start a fresh row. The remaining row content
   // rect must describe the fresh row, which starts at y = 20, not the top of
   // the layout.
   //
   MulleLayoutInit( &layout, CGRectMake( 0, 0, 100, 100), MulleEdgeInsetsZero);

   row = MulleLayoutAddRowWithHeight( &layout, 20, MulleEdgeInsetsZero);
   mulle_printf( "row x=%.1f y=%.1f w=%.1f h=%.1f\n",
                 row.origin.x, row.origin.y,
                 row.size.width, row.size.height);

   remaining = MulleLayoutGetRemainingRowContentRect( &layout);
   mulle_printf( "remaining x=%.1f y=%.1f w=%.1f h=%.1f\n",
                 remaining.origin.x, remaining.origin.y,
                 remaining.size.width, remaining.size.height);

   return( 0);
}
