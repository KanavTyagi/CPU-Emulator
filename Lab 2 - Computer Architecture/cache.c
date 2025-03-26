#include "cache.h"

// Cache state flags (User-controlled)
mapping cache_mapping_mode = ASSOCIATIVE_MAPPING;  // setting the default mapping mode to be associative
write_policy cache_write_policy = WRITE_THROUGH;  // setting the defffault to be write through
cache_line cache_mem[CACHE_SIZE] = {0};


void cache_init() {


    for (int i = 0; i < CACHE_SIZE; i++) {
        cache_mem[i].address = 0xFFFF; // Invalid default address
        cache_mem[i].data = (0x00 + i) ;     // Clear data
        cache_mem[i].dirty = 0;         // Mark as clean
        cache_mem[i].status = 0;        // Mark as inactive (not valid)
    }

}

void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B) {

    // cache access has no time pebnalty
    
    // Check if we are reading or writing
    if (R_OR_W == READING) {
        // If we are reading, check whether it's a word or a byte
        if (W_O_B == WORD) {
            // Read a word from memory
            unsigned short cache_index = check_cache(mar, W_O_B);
			if (cache_index > 0) {
				*mbr = cache_mem[cache_index].data;
		    }

        }
        else if (W_O_B == BYTE) {
            // Read a byte from memory
            *mbr = memory.byte[mar] & MASK_BYTE; // Ensure only the lower byte is kept
#ifdef DEBUG
            printf("Read Byte from Memory at address 0x%04X: 0x%02X\n", mar, *mbr);
#endif

        }
    }
    else if (R_OR_W == WRITING) {
        // If we are writing, check whether it's a word or a byte
        if (W_O_B == WORD) {
            // Write a word to memory
            memory.word[mar >> 1] = *mbr;
#ifdef DEBUG
            printf("Wrote Word to Memory at address 0x%04X: 0x%04X\n", mar, *mbr);
#endif

        }
        else if (W_O_B == BYTE) {
            // Write a byte to memory
            memory.byte[mar] = *mbr & MASK_BYTE; // Store only lower 8 bits
#ifdef DEBUG
            printf("Wrote Byte to Memory at address 0x%04X: 0x%02X\n", mar, *mbr);
#endif

        }
    }

}

unsigned short check_cache(unsigned short mar , Word_Or_Byte W_O_B) {

    // so first we will check is the cache address is in the cache or not 

	if (cache_mapping_mode == DIRECT_MAPPING) {
		// Direct Mapping
		unsigned short index = HASH_FUNCTION(mar);
		if (cache_mem[index].address == mar) {
			// Cache hit
            return index;
		}
		else {
			// Cache miss
			// Update cache line

            
		}
	}
	//else if (cache_mapping_mode == ASSOCIATIVE_MAPPING) {
	//	// Associative Mapping
	//	unsigned short hit_index = CACHE_SIZE;
	//	bool hit = false;
	//	for (int i = 0; i < CACHE_SIZE; i++) {
	//		if (cache_mem[i].address == mar) {
	//			// Cache hit
	//			hit = true;
	//			hit_index = i;
	//			break;
	//		}
	//	}

	//	if (hit) {
	//		// Cache hit
	//		Associative_hit(hit_index);
	//	}
	//	else {
	//		// Cache miss
	//		// Find the oldest cache line
	//		unsigned char oldest_age = 0;
	//		unsigned short oldest_index = 0;
	//		for (int i = 0; i < CACHE_SIZE; i++) {
	//			if (cache_mem[i].age > oldest_age) {
	//				oldest_age = cache_mem[i].age;
	//				oldest_index = i;
	//			}
	//		}

	//		// Update cache line
	//		cache_mem[oldest_index].address = mar;
	//		cache_mem[oldest_index].data = memory.word[mar >> 1];
	//		cache_mem[oldest_index].dirty = 0; // Mark as clean
	//		cache_mem[oldest_index].status = 1; // Mark as active
	//		cache_mem[oldest_index].age = 0; // Reset age
	//	}
	//}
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
            unsigned char low = cache_mem[i].data;
            unsigned char high = cache_mem[i + 1].data;
            unsigned short word = ((unsigned short)high << 8) | low;
            printf(" 0x%04X  |", word);
        }
        else {
            // Byte View
            printf("  0x%02X  |", cache_mem[i].data);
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
