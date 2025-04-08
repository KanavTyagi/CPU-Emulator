#pragma once
/*
 * File Name: Cache.h
 * Created: 20th March 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This header file defines macros, structures, and function prototypes for handling
 * various  cache mapping and write policy functions
 */
#include "Branch_Inst.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Loader.h"


#define INVALID -1 // to mark things as invalid 
#define CACHE_SIZE 32  // Number of cache lines
#define CACHE_SIZE_WORD 16  // Number of cache lines 
#define MAX_AGE 15 // sincw cache start from the age 0 this is the max age for cahce
#define HASH_FUNCTION(x) ((x >> 1) % CACHE_SIZE_WORD)  // Hash function for direct mapping
#define HIT_RATIO ((float)hit_count / (1.0 * (hit_count + miss_count)))  // Cache hit ratio
#define ADDR_ALIGN_MASK 0xFFFE  // Mask to align address to word boundary
#define BYTE_SIZE 8 // this is the number of bits in a byte
#define MAR_CHECK_MASK 0x01 // to check if the address is odd or even 
 // Cache Mapping Modes
typedef enum {
    DIRECT_MAPPING,
    ASSOCIATIVE_MAPPING
} mapping;

// Write Policies
typedef enum {
    WRITE_THROUGH,
    WRITE_BACK
} write_policy;

// Cache line structure
typedef struct {
    unsigned short address;      // Memory address 
    unsigned short data; // Contents can be accessed as a word or byte
    bool dirty;        // Dirty bit (1 = modified, 0 = clean)
    bool status; // 1 - in use 0 - bot in use 
    unsigned char age; // age of the cache line used to manage the LRU and MRU
} cache_line;

// Cache memory storage
extern cache_line cache_mem[CACHE_SIZE_WORD];
extern int hit_count;  // Number of cache hits
extern int miss_count;  // Number of cache misses

// Cache state 
extern mapping cache_mapping_mode;  // Current mapping mode 
extern write_policy cache_write_policy;  // Current write policy 
extern int max_age; // current max age of the cache line to keep traack of the MRU age

// Function prototypes
extern void cache_init(); // initialize the cache lines

// the cache bus that the cpu checks adn if needed this function calls the bus
extern void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W,
    Word_Or_Byte W_O_B);

extern void update_cache_config(void); // changes the cache mapping policy or writing policy

// Display the cache either as a word or a byte
extern void cache_display();

// after everything is takencare of this fincctions perform the actual read or write to the cache
extern void access_cache_line_data(cache_line* line, unsigned short mar, unsigned short* mbr,
    Read_Or_Write rdwr, Word_Or_Byte bw);

// handles cache hit accordingly 
extern void handle_cache_hit(cache_line* line, unsigned short mar, unsigned short* mbr,
    Read_Or_Write rdwr, Word_Or_Byte bw);


// handles cache miss accordingly 
extern void handle_cache_miss(cache_line* line, int line_index, unsigned short mar,
    unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw);


// if a cache miss checks the policy adn sees if we need to write the evicted line to the primary memory
extern void maybe_write_back(cache_line* line);

// checks the mapping policy and then finda the appropriate cache line that needs to be assigned 
extern cache_line* find_or_allocate_line(unsigned short mar, bool* is_hit);

// associative cache finctions 
extern int find_lru_line(void); // finds either the line that would be evicted or an empty line
extern int find_associative_match(unsigned short aligned_addr); // checks if the addr is already in the cache
extern void update_lru(int accessed_index); // updates the age of the cache line. assumes the provided inde as mru












