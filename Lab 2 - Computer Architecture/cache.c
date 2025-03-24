#include "cache.h"

// Cache state flags (User-controlled)
mapping cache_mapping_mode = ASSOCIATIVE_MAPPING;  // setting the default mapping mode to be associative
write_policy cache_write_policy = WRITE_THROUGH;  // setting the defffault to be write through
cache_line cache_mem[CACHE_SIZE] = {0};


void cache_init() {


    for (int i = 0; i < CACHE_SIZE; i++) {
        cache_mem[i].address = 0xFFFF; // Invalid default address
        cache_mem[i].data.word = 0x1100 ;     // Clear data
        cache_mem[i].dirty = 0;         // Mark as clean
        cache_mem[i].status = 0;        // Mark as inactive (not valid)
    }

}

void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B) {

}

void cache_display() {
    int display_option;

    printf("\nHow would you like to view the cache?\n");
    printf("1 - Word View\n");
    printf("2 - Byte View\n");
    printf("Enter choice: ");
    scanf("%d", &display_option);

    printf("\n================================================\n");
    printf("CACHE CONTENTS (%s MODE)\n", (display_option == 1) ? "WORD" : "BYTE");
    printf("================================================\n");
    printf("| Index |   Address   |   Data   | Dirty | Active |\n");
    printf("------------------------------------------------\n");
    unsigned short efective_size = CACHE_SIZE;
    unsigned short step = 1;
    if (display_option == 1) {
        step = 2;
    }
    
    for (int i = 0; i < CACHE_SIZE; i += step) {
        printf("|  %2d   |  0x%04X   |", i, cache_mem[i].address);

        if (display_option == 1) {
            // Word View
            printf("  0x%04X  |", cache_mem[i].data.word);
        }
        else {
            // Byte View
            printf("  0x%02X  |", cache_mem[i].data.byte.low);
        }

        printf("   %s   |   %s   |\n",
            (cache_mem[i].dirty ? "YES " : " NO "),
            (cache_mem[i].status ? "YES " : " NO "));
    }

    printf("================================================\n");
}


// now lets write the function that access that handles a hit

void Associative_hit(unsigned short hit_index) {
    // if it is a hit then we would change the age of the cahe line to 0
   
}
