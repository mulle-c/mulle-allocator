#include <mulle-allocator/mulle-allocator.h>

#include <stdio.h>
#include <stdlib.h>


MULLE_C_NO_RETURN
static void   fail( struct mulle_allocator *allocator, void *block, size_t size)
{
   MULLE_C_UNUSED( allocator);
   MULLE_C_UNUSED( block);
   MULLE_C_UNUSED( size);

   printf( "fail was called\n");
   exit( 1);
}


static void   *my_reallocarray( void *block,
                                size_t n,
                                size_t size,
                                struct mulle_allocator *allocator)
{
   if( ! n)
      printf( "reallocarray zero\n");
   else
      if( n == (size_t) -1)
         printf( "reallocarray overflow\n");
      else
         printf( "reallocarray n=%zu size=%zu\n", n, size);

   MULLE_C_UNUSED( block);
   MULLE_C_UNUSED( allocator);
   return( (void *) 1);  // non-NULL, so there is no fail
}


static void   *my_calloc( size_t n,
                          size_t size,
                          struct mulle_allocator *allocator)
{
   if( ! n)
      printf( "calloc zero\n");
   else
      printf( "calloc n=%zu size=%zu\n", n, size);

   MULLE_C_UNUSED( allocator);
   return( (void *) 1);  // non-NULL, so there is no fail
}


int   main( void)
{
   struct mulle_allocator   a = mulle_allocator_stdlib;

   a.calloc       = my_calloc;
   a.reallocarray = my_reallocarray;
   a.fail         = fail;

   // try_ must pass the arguments through unchanged, just like the funnel
   if( mulle_allocator_try_reallocarray( &a, NULL, 0, 4) != (void *) 1)
      return( 1);
   if( mulle_allocator_try_reallocarray( &a, NULL, (size_t) -1, 2) != (void *) 1)
      return( 2);
   if( mulle_allocator_try_malloc( &a, 8) != (void *) 1)
      return( 3);
   if( mulle_allocator_try_realloc( &a, NULL, 8) != (void *) 1)
      return( 4);
   if( mulle_allocator_try_allocarray( &a, 3, 4) != (void *) 1)
      return( 5);
   if( mulle_allocator_try_calloc( &a, 0, 4) != (void *) 1)
      return( 6);
   if( mulle_allocator_try_calloc( &a, 2, 4) != (void *) 1)
      return( 7);

   printf( "OK\n");
   return( 0);
}
