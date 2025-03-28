#pragma once

#include "Branch_Inst.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Loader.h"



#define CACHE_SIZE 32  // Number of cache lines
#define CACHE_SIZE_WORD 16  // Number of cache lines 
#define HASH_FUNCTION(x) ((x >> 1) % CACHE_SIZE_WORD)  // Hash function for direct mapping


// Cache Mapping Modes
typedef enum { DIRECT_MAPPING, ASSOCIATIVE_MAPPING } mapping;

// Write Policies
typedef enum { WRITE_THROUGH, WRITE_BACK } write_policy;

// Cache line structure
typedef struct {
    unsigned short address;      // Memory address (word-aligned)
    unsigned short data; // Contents (can be accessed as a word or byte)
    bool dirty;        // Dirty bit (1 = modified, 0 = clean)
    bool status; // 1 - in use 0 - bot in use 
	unsigned char age; // age of the cache line
} cache_line;

// Cache memory storage
extern cache_line cache_mem[CACHE_SIZE_WORD];
extern int hit_count;  // Number of cache hits
extern int miss_count;  // Number of cache misses
// Cache state flags (User-controlled)
extern mapping cache_mapping_mode;  // Current mapping mode (Direct/Associative)
extern write_policy cache_write_policy;  // Current write policy 
extern int max_age; // max age of the cache line

// Function prototypes
extern void cache_init();
extern void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B);
//extern unsigned short check_cache(unsigned short mar, Word_Or_Byte W_O_B);

//void cache_set_mapping(mapping mode);
//void cache_set_write_policy(write_policy policy);
extern void cache_display(); // Debugging function
//void cache_flush(); // in the case of write back we would add everything to the memory when exiting.

extern void Associative_hit(unsigned short hit_index);


// associative cache finctions 
extern int find_lru_line(void);
extern int find_associative_match(unsigned short aligned_addr);
extern void update_lru(int accessed_index);




