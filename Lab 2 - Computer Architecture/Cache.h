#pragma once

#include "Branch_Inst.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Loader.h"


#define INVALID -1
#define CACHE_SIZE 32  // Number of cache lines
#define CACHE_SIZE_WORD 16  // Number of cache lines 
#define MAX_AGE 15
#define HASH_FUNCTION(x) ((x >> 1) % CACHE_SIZE_WORD)  // Hash function for direct mapping
#define HIT_RATIO ((float)hit_count / (1.0 * (hit_count + miss_count)))  // Cache hit ratio
#define ADDR_ALIGN_MASK 0xFFFE  // Mask to align address to word boundary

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
extern void cache_init(); // initialize the cache 

// the cache bus that the cpu checks before the primary 
extern void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B);

// Display the cache 
extern void cache_display(); 

// associative cache finctions 
extern int find_lru_line(void);
extern int find_associative_match(unsigned short aligned_addr);
extern void update_lru(int accessed_index);
extern void update_cache_config(void);
extern void access_cache_line_data(cache_line* line, unsigned short mar, unsigned short* mbr,
                                    Read_Or_Write rdwr, Word_Or_Byte bw);

extern void handle_cache_hit(cache_line* line, unsigned short mar, unsigned short* mbr, 
                                    Read_Or_Write rdwr, Word_Or_Byte bw);

extern void handle_cache_miss(cache_line* line, int line_index, unsigned short mar,
                                unsigned short* mbr, Read_Or_Write rdwr,Word_Or_Byte bw);

extern void maybe_write_back(cache_line* line); 
extern cache_line* find_or_allocate_line(unsigned short mar, bool* is_hit);




