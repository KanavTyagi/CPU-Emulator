#pragma once

#include "Branch_Inst.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Loader.h"



#define CACHE_SIZE 32  // Number of cache lines




// Cache Mapping Modes
typedef enum { DIRECT_MAPPING, ASSOCIATIVE_MAPPING } mapping;

// Write Policies
typedef enum { WRITE_THROUGH, WRITE_BACK } write_policy;

// Union for storing data as a word or individual bytes
typedef union {
    unsigned short word;    // Two-byte word access
    struct {
        unsigned char low;  // Lower byte
        unsigned char high; // Higher byte
    } byte;
} cache_data;

// Cache line structure
typedef struct {
    unsigned short address;      // Memory address (word-aligned)
    cache_data data; // Contents (can be accessed as a word or byte)
    bool dirty;        // Dirty bit (1 = modified, 0 = clean)
    bool status; // 1 - in use 0 - bot in use 
} cache_line;

// Cache memory storage
extern cache_line cache_mem[CACHE_SIZE];

// Cache state flags (User-controlled)
extern mapping cache_mapping_mode;  // Current mapping mode (Direct/Associative)
extern write_policy cache_write_policy;  // Current write policy 

// Function prototypes
extern void cache_init();
//void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B); 
//void cache_set_mapping(mapping mode);
//void cache_set_write_policy(write_policy policy);
extern void cache_display(); // Debugging function
//void cache_flush(); // in the case of write back we would add everything to the memory when exiting.

extern void Associative_hit(unsigned short hit_index);




