/* tests.c */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "tests.h"
#ifndef DEBUG
   #define DEBUG
#endif
#include "mem.h"
#undef DEBUG

extern struct mem* head_mem_list;

static FILE* file_for_logs = NULL;
static void info_about_heap();
static uint64_t allocated_bytes();

void start_tests( FILE* file) {
   file_for_logs = file;
   info_about_heap(); 
   char* ptr = _malloc( 1 );
   ptr[0] = 'a';
   info_about_heap();

   void* ptr2 = _malloc( 4050 );
   memcpy( ptr2, "abc", 4);
   info_about_heap();
   assert( *ptr == 'a' );
   

   _free( ptr );
   assert( strcmp( ptr2, "abc") == 0 );
   info_about_heap();
   
   _free( ptr2 );
   info_about_heap();
   assert( allocated_bytes() == 0 );
}

static void info_about_heap() {
   memalloc_debug_heap( file_for_logs, head_mem_list );
}

static uint64_t allocated_bytes() {
   return summary_allocated_bytes( head_mem_list );
}
