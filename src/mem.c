/* mem.c */

#include "mem.h"

static size_t const PAGE_SIZE = 4 * 1024;
static size_t const MINIMAL_BLOCK_SIZE = 32;
static size_t const INITIAL_HEAP_SIZE = PAGE_SIZE;

static struct mem* mmap_new_region( void* desired_address, size_t size );
static void try_merge_with_next_region( struct mem* node );
enum return_stat {
    STAT_OK = 0,
    STAT_ERROR
 };

#ifndef DEBUG
   static struct mem* head_mem_list = NULL;
#else
   struct mem* head_mem_list = NULL;
#endif

static struct mem* get_head_of_heap(void) {
   

   if ( head_mem_list != NULL ) {
         return head_mem_list;
   }
   
   head_mem_list = mmap_new_region( ((void*)0x04040000), INITIAL_HEAP_SIZE );

   if ( head_mem_list == NULL ) {
      return NULL;
   }
   

   head_mem_list->next = NULL;
   head_mem_list->prev = NULL;
   head_mem_list->capacity = INITIAL_HEAP_SIZE - sizeof( struct mem );
   head_mem_list->is_free = 1;
   return head_mem_list;
}

 /* node followed by new_node */
static enum return_stat split_mem( struct mem* node, size_t query ) {

   if ( node == NULL || node->capacity < MINIMAL_BLOCK_SIZE + query + sizeof( struct mem ) ) {
      return STAT_ERROR;
   }
      
   struct mem* new_node = (void*)( (char*)node + sizeof( struct mem ) + query ); /* new_node pointing to the first byte of free region */
   new_node->capacity = node->capacity - query - sizeof( *new_node );
   node->capacity = query;
   new_node->is_free = true;
   new_node->next = node->next;
   if ( node->next != NULL ) {
      node->next->prev = new_node;
   }
   new_node->prev = node;
   node->next = new_node;
   
   return STAT_OK;
} 

void* _malloc( size_t query ) {  /* we should give query + sizeof( struct mem ) bytes */
   struct mem* node = get_head_of_heap();
   if ( node == NULL ) {
      return NULL;
   }
   struct mem* prev_node = node;
   for( ; node != NULL; prev_node = node, node = node->next ) {
      if ( node->is_free == false ) {
         continue;
      }

      if ( node->capacity < query ) {
         continue;
      }
      
      /* assumed we find region where free space is >= query */
      if ( node->capacity < query + sizeof( struct mem ) + MINIMAL_BLOCK_SIZE ) { /* capacity is too short to split this region  */
         node->is_free = false;
         return (void*)((char*)node + sizeof( struct mem ) );
      } 
      /* capacity >= query + sizeof( struct mem ) + MINIMAL_BLOCK_SIZE, so we can split it */
      
      if ( split_mem( node, query ) == STAT_ERROR ) {
         return NULL;
      }
      node->is_free = false;
      
      return (void*)( (char*)node + sizeof( *node ) );
   }
   /* node = NULL, so we could not find appropriate region */ /* than map new region */
   struct mem* new_node = mmap_new_region( (char*)prev_node + sizeof( struct mem ) + prev_node->capacity, query );
   if ( new_node == NULL ) { return NULL; }
   prev_node->next = new_node;
   new_node->prev = prev_node;
   split_mem( new_node, query );
   new_node->is_free = false;

   return (void*)( (char*)new_node + sizeof( struct mem ) );   
}  

static struct mem* mmap_new_region( void* desired_address, size_t query ) {
   
   struct mem* new_node = NULL;
   size_t needed_size = query + sizeof( struct mem );
   size_t size_to_allocated = 0;
   if ( needed_size % PAGE_SIZE == 0 ) {
      size_to_allocated = needed_size;
   }
   else {
      size_t page_count = (size_t)( needed_size/PAGE_SIZE ) + 1;
      size_to_allocated = page_count * PAGE_SIZE;
   }
   new_node = mmap( desired_address, 
                    size_to_allocated, 
                    PROT_READ | PROT_WRITE,
                    MAP_ANONYMOUS | MAP_PRIVATE | MAP_FIXED_NOREPLACE,
                    -1, 0 );
   if ( new_node != MAP_FAILED ) {
      new_node->capacity = size_to_allocated - sizeof( struct mem );
      new_node->next = NULL;
      new_node->prev = NULL; 
      new_node->is_free = true; 
      return new_node;
   }
   new_node = mmap( NULL,
                     size_to_allocated,
                     PROT_READ | PROT_WRITE,
                     MAP_ANONYMOUS | MAP_PRIVATE,
                     -1, 0 );
   if ( new_node == MAP_FAILED ) {
      return NULL;
   }
   new_node->capacity = size_to_allocated - sizeof( struct mem );
   new_node->next = NULL;
   new_node->prev = NULL; 
   new_node->is_free = true; 
   return new_node;
}

void _free( void* memory ) {
   
   if ( memory == NULL ) {
      return;
   }
   struct mem* node = (void*)( (char*)memory - sizeof( struct mem ) );
   node->is_free = true;
   try_merge_with_next_region( node );
   node = node->prev;
   try_merge_with_next_region( node );
   
}

static void try_merge_with_next_region( struct mem* node ) {
   
  if ( node != NULL && node->next != NULL && node->is_free == true && node->next->is_free == true &&
           (char*)node + sizeof( struct mem ) + node->capacity  == (char*)node->next ) { /* merge with next region */
      node->capacity = node->capacity + node->next->capacity + sizeof( struct mem );
      if ( node->next->next != NULL ) { node->next->next->prev = node; }
      node->next = node->next->next;
   }
}   
