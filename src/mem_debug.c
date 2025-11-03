/* mem_debug.c */
#include <stdio.h>
#include <inttypes.h>
#ifndef DEBUG
   #define DEBUG
#endif
#include "mem.h"
#undef DEBUG 
void memalloc_debug_struct_info( FILE* f, struct mem const* const address ) {
   uint64_t i = 0;
   
   fprintf( f, "start: %p\nsize: %"PRIu64"\nis_free: %d\n",
            (void*)address,
            address->capacity,
            address->is_free );
   for( i = 0;
            i < DEBUG_FIRST_BYTES && i < address->capacity;
         ++i ) {
      fprintf( f, "%hhX", ((char*)address)[ sizeof( struct mem ) + i ] );
   }
   putc( '\n', f );
}

void memalloc_debug_heap( FILE* f, struct mem const* ptr ) {
   fprintf( f, "start debugging _malloc" );
   for( ; ptr; ptr = ptr->next ) {
      memalloc_debug_struct_info( f, ptr );
   }
   fprintf( f, "end debuging _malloc \n");
}

uint64_t summary_allocated_bytes( struct mem const* head ) {
   uint64_t counter = 0;
   struct mem const* ptr = head;
   for( ; ptr; ptr = ptr->next ) {
      if( ptr->is_free == false ) {
         counter += ptr->capacity;
      }
   }
   return counter;
}
