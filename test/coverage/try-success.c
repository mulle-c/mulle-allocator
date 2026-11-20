#include <mulle-allocator/mulle-allocator.h>

#include <stdio.h>


static int   test_allocator( struct mulle_allocator *allocator)
{
   int            *p;
   unsigned char  *z;
   void           *q;
   size_t         i;

   p = mulle_allocator_try_malloc( allocator, 4 * sizeof( int));
   if( ! p)
      return( -1);
   for( i = 0; i < 4; i++)
      p[ i] = (int) i + 1;

   p = mulle_allocator_try_realloc( allocator, p, 8 * sizeof( int));
   if( ! p)
      return( -2);
   for( i = 0; i < 4; i++)
      if( p[ i] != (int) i + 1)
         return( -3);

   p = mulle_allocator_try_reallocarray( allocator, p, 2, sizeof( int));
   if( ! p)
      return( -4);
   if( p[ 0] != 1 || p[ 1] != 2)
      return( -5);
   mulle_allocator_free( allocator, p);

   z = mulle_allocator_try_calloc( allocator, 8, 1);
   if( ! z)
      return( -6);
   for( i = 0; i < 8; i++)
      if( z[ i])
         return( -7);
   mulle_allocator_free( allocator, z);

   q = mulle_allocator_try_allocarray( allocator, 4, sizeof( int));
   if( ! q)
      return( -8);
   mulle_allocator_free( allocator, q);
   return( 0);
}


static int   test_default( void)
{
   void   *p;

   p = mulle_try_malloc( 16);
   if( ! p)
      return( -1);
   p = mulle_try_realloc( p, 32);
   if( ! p)
      return( -2);
   mulle_free( p);

   p = mulle_try_calloc( 4, 8);
   if( ! p)
      return( -3);
   mulle_free( p);

   p = mulle_try_allocarray( 4, 8);
   if( ! p)
      return( -4);
   mulle_free( p);

   p = mulle_try_reallocarray( NULL, 4, 8);
   if( ! p)
      return( -5);
   mulle_free( p);
   return( 0);
}


int   main( void)
{
   int   rc;

   rc  = test_allocator( NULL);
   rc |= test_allocator( &mulle_allocator_default);
   rc |= test_allocator( &mulle_allocator_stdlib);
   rc |= test_default();

   if( rc)
      return( rc);
   printf( "OK\n");
   return( 0);
}
