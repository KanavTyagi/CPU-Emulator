#include "cache.h"

// Cache state flags (User-controlled)
mapping cache_mapping_mode = ASSOCIATIVE_MAPPING;  // setting the default mapping mode to be associative
write_policy cache_write_policy = WRITE_THROUGH;  // setting the defffault to be write through
cache_line cache_mem[CACHE_SIZE_WORD] = {0};
int hit_count = 0;  // Number of cache hits
extern int miss_count = 0;  // Number of cache misses

void cache_init() {


    for (int i = 0; i < CACHE_SIZE_WORD; i++) {
        cache_mem[i].address = 0xFFFF; // Invalid default address
        cache_mem[i].data = (i) ;     // Clear data
        cache_mem[i].dirty = 0;         // Mark as clean
        cache_mem[i].status = 0;        // Mark as inactive (not valid)
    }

}


void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw) {
    unsigned short aligned_addr = mar & 0xFFFE;
    unsigned short index = (mar >> 1) % CACHE_SIZE_WORD; // word-aligned index

    cache_line* line = &cache_mem[index];
    bool is_hit = line->status && line->address == aligned_addr;

    if (is_hit) {
        hit_count++;

		printf("Cache Hit\n");

        // ====================== HIT ======================
        if (rdwr == READING) {
            if (bw == WORD) {
                *mbr = line->data;
            }
            else {
                // Byte read
                if ((mar & 0x1) == 0)
                    *mbr = line->data & 0x00FF;         // Low byte
                else
                    *mbr = (line->data >> 8) & 0x00FF;  // High byte
            }
        }
        else { // WRITING
            if (bw == WORD) {
                line->data = *mbr;
            }
            else {
                // Byte write (preserve the other byte)
                if ((mar & 0x1) == 0) {
                    // Low byte write
                    line->data = (line->data & 0xFF00) | (*mbr & 0x00FF);
                }
                else {
                    // High byte write
                    line->data = (line->data & 0x00FF) | ((*mbr & 0x00FF) << 8);
                }
            }
            line->dirty = true;
        }
    }
    else {
        miss_count++;
        // ====================== MISS ======================
        // Step 1: Write back if dirty
        if (line->status && line->dirty) {
            unsigned short writeback_data = line->data;
            bus(line->address, &writeback_data, WRITING, WORD); // write back
        }

        // Step 2: Fetch new word from memory
        unsigned short mem_data = 0;
        bus(aligned_addr, &mem_data, READING, WORD); // fetch word from memory

        // Step 3: Update cache line
        line->address = aligned_addr;
        line->data = mem_data;
        line->status = true;
        line->dirty = false;

        // Step 4: Process the current access
        if (rdwr == READING) {
            if (bw == WORD) {
                *mbr = mem_data;
            }
            else {
                if ((mar & 0x1) == 0)
                    *mbr = mem_data & 0x00FF;
                else
                    *mbr = (mem_data >> 8) & 0x00FF;
            }
        }
        else { // WRITING
            if (bw == WORD) {
                line->data = *mbr;
            }
            else {
                if ((mar & 0x1) == 0) {
                    line->data = (mem_data & 0xFF00) | (*mbr & 0x00FF); // low byte
                }
                else {
                    line->data = (mem_data & 0x00FF) | ((*mbr & 0x00FF) << 8); // high byte
                }
            }
            line->dirty = true;
        }
    }
}




//void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B) {
//
//    
//    
//    // Check if we are reading or writing
//    if (R_OR_W == READING) {
//        // If we are reading, check whether it's a word or a byte
//        if (W_O_B == WORD) {
//
//        }
////        else if (W_O_B == BYTE) {
////            // Read a byte from memory
////            *mbr = memory.byte[mar] & MASK_BYTE; // Ensure only the lower byte is kept
////#ifdef DEBUG
////            printf("Read Byte from Memory at address 0x%04X: 0x%02X\n", mar, *mbr);
////#endif
////
////        }
//    }
////    else if (R_OR_W == WRITING) {
////        // If we are writing, check whether it's a word or a byte
////        if (W_O_B == WORD) {
////            // Write a word to memory
////            memory.word[mar >> 1] = *mbr;
////#ifdef DEBUG
////            printf("Wrote Word to Memory at address 0x%04X: 0x%04X\n", mar, *mbr);
////#endif
////
////        }
////        else if (W_O_B == BYTE) {
////            // Write a byte to memory
////            memory.byte[mar] = *mbr & MASK_BYTE; // Store only lower 8 bits
////#ifdef DEBUG
////            printf("Wrote Byte to Memory at address 0x%04X: 0x%02X\n", mar, *mbr);
////#endif
////
////        }
////    }
//
//}

//unsigned short check_cache(unsigned short* mbr, unsigned short mar , Word_Or_Byte W_O_B, Read_Or_Write R_OR_W) {
//
//    // so first we will check is the cache address is in the cache or not 
//
//	if (cache_mapping_mode == DIRECT_MAPPING) {
//		// Direct Mapping
//		unsigned short index = HASH_FUNCTION(mar);
//		if (cache_mem[index].address == mar) {
//			// Cache hit
//            return index;
//		}
//		else {
//			// Cache miss
//			// Update cache line
//
//            
//		}
//	}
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
//}


void cache_display() {
    int display_option;
	printf("\n HIT : %d \n MISS : %d \n", hit_count, miss_count);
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
    
    for (int i = 0; i < CACHE_SIZE_WORD; i +=1) {
        printf("|  %2d   |  0x%04X   |", i, cache_mem[i].address);

        if (display_option == 1) {
            printf(" 0x%04X  |", cache_mem[i].data);
        }
        else {
            // BYTE VIEW: split into two bytes
            unsigned short full_word = cache_mem[i].data;
            unsigned char  low_byte  = (unsigned char)( full_word        & 0x00FF );
            unsigned char  high_byte = (unsigned char)((full_word >> 8) & 0x00FF );
            // Print them side-by-side for clarity
            printf("  LB=0x%02X HB=0x%02X |", low_byte, high_byte);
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
