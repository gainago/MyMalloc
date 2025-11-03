#ifndef _MEM_H_
#define _MEM_H_
/* mem.h */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include <sys/mman.h> 

struct mem;

#pragma pack(push, 1)
struct mem {
   struct mem* next;
   struct mem* prev;
   size_t capacity; /* count of bytes in region without struct mem at top */
   bool is_free;
};
#pragma pack(pop)

void* _malloc( size_t query );
void _free( void* mem );

#ifdef DEBUG
#define DEBUG_FIRST_BYTES 4

void memalloc_debug_struct_info( FILE* f, struct mem const* const address );

void memalloc_debug_heap( FILE* f, struct mem const* ptr );

uint64_t summary_allocated_bytes( struct mem const* head );
#endif /* DEBUG */

#endif /* _MEM_H_ */
