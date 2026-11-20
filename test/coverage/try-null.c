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


static void   *null_reallocarray( void *block,
                                  size_t n,
                                  size_t size,
                                  struct mulle_allocator *allocator)
{
   MULLE_C_UNUSED( block);
   MULLE_C_UNUSED( n);
   MULLE_C_UNUSED( size);
   MULLE_C_UNUSED( allocator);
   return( NULL);
}


static void   *null_calloc( size_t n,
                            size_t size,
                            struct mulle_allocator *allocator)
{
   MULLE_C_UNUSED( n);
   MULLE_C_UNUSED( size);
   MULLE_C_UNUSED( allocator);
   return( NULL);
}


int   main( void)
{
   struct mulle_allocator   a = mulle_allocator_stdlib;

   a.reallocarray = null_reallocarray;
   a.calloc       = null_calloc;
   a.fail         = fail;

   // try_ returns NULL and must not consult the fail handler
   if( mulle_allocator_try_malloc( &a, 16))
      return( 1);
   if( mulle_allocator_try_calloc( &a, 2, 8))
      return( 2);
   if( mulle_allocator_try_allocarray( &a, 2, 8))
      return( 3);
   if( mulle_allocator_try_realloc( &a, NULL, 16))
      return( 4);
   if( mulle_allocator_try_reallocarray( &a, NULL, 2, 8))
      return( 5);

   printf( "OK\n");
   return( 0);
}
