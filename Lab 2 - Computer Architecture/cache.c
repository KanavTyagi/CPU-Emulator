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

 // working direct access cache 
//void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw) {
//    unsigned short aligned_addr = mar & 0xFFFE;
//	unsigned short index = HASH_FUNCTION(mar); // Direct mapping (hash function
//
//
//    cache_line* line = &cache_mem[index];
//    bool is_hit = line->status && line->address == aligned_addr;
//
//    if (is_hit) {
//        hit_count++;
//#ifdef DEBUG
//		printf("Cache Hit\n");
//#endif
//        //  HIT 
//        if (rdwr == READING) {
//            if (bw == WORD) {
//                *mbr = line->data;
//            }
//            else {
//                // Byte read
//                if ((mar & 0x1) == 0)
//                    *mbr = line->data & 0x00FF;         // Low byte
//                else
//                    *mbr = (line->data >> 8) & 0x00FF;  // High byte
//            }
//        }
//        else { // WRITING
//            if (bw == WORD) {
//                line->data = *mbr;
//            }
//            else {
//                // Byte write (preserve the other byte)
//                if ((mar & 0x1) == 0) {
//                    // Low byte write
//                    line->data = (line->data & 0xFF00) | (*mbr & 0x00FF);
//                }
//                else {
//                    // High byte write
//                    line->data = (line->data & 0x00FF) | ((*mbr & 0x00FF) << 8);
//                }
//            }
//            line->dirty = TRUE; // mark as dirty
//            if (cache_write_policy == WRITE_THROUGH) {
//                bus(mar, mbr, WRITING, bw); // imediatly write to primary memory
//                line->dirty = false; // since we already wrote to the memory we can set it to false 
//            }
//            
//        }
//    }
//    else { //  MISS 
//        miss_count++;
//        
//        // so if it is in write back mode then we are cheking the dirty bit
//        // and if it is set then we write to the memory otherwise we dont'
//        // adn if it is write through then we dont need to write to the memory
//        // as it is consistant with the cache adn in that case by design 
//        // the dirty bit should not be set so the bus wont be calles 
//        if (line->status && line->dirty) {
//            unsigned short writeback_data = line->data;
//            bus(line->address, &writeback_data, WRITING, WORD); // write back
//        }
//
//        // since it is a miss we need to Fetch new word from memory
//        // and it doesnt matteer if it is word or byte we will get the word
//        // as our machine is word based
//        unsigned short mem_data = 0;
//        bus(aligned_addr, &mem_data, READING, WORD); // fetch word from memory
//
//        // Update cache line
//        line->address = aligned_addr;
//        line->data = mem_data;
//        line->status = TRUE;
//        line->dirty = FALSE; // since it is just now being picked from the mem the dirty bit wont be set
//
//        // Process the  access
//        if (rdwr == READING) {
//            if (bw == WORD) {
//                *mbr = mem_data;
//            }
//            else {
//                if ((mar & 0x1) == 0) {// if the lower address is being accessed then mar will be even
//                    *mbr = mem_data & 0x00FF;
//                }
//                else { // else if the higher address is being accessed then mar will be odd
//                    *mbr = (mem_data >> 8) & 0x00FF;
//                }
//                    
//            }
//        }
//        else { // WRITING
//            if (bw == WORD) {
//                // add the data to the cache line 
//                line->data = *mbr;
//            }
//            else {
//                // if it is a byte operation then we still need to preserve
//                // the hogher or the lower bit so for this we will
//                // use bit masking
//                // if mar odd then update the higher byte 
//                // ekse update the lower byte
//				// but keep the other byte constat or same as the cache line
//                if ((mar & 0x1) == 0) {
//                    line->data = (mem_data & 0xFF00) | (*mbr & 0x00FF); // low byte
//                }
//                else {
//                    line->data = (mem_data & 0x00FF) | ((*mbr & 0x00FF) << 8); // high byte
//                }
//            }
//            line->dirty = true; // mark as dirty since we updated the contents
//            if (cache_write_policy == WRITE_THROUGH) {
//                bus(mar, mbr, WRITING, bw); // imediatly write to primary memory
//                line->dirty = false; // since we already wrote to the memory we can set it to false 
//            }
//        }
//    }
//}
//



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
    printf("| Index |   Address   |   Data   | Dirty | Active | AGE | \n");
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

        printf("   %s   |   %s   |  %d  |\n",
            (cache_mem[i].dirty ? "YES " : " NO "),
            (cache_mem[i].status ? "YES " : " NO "),
            cache_mem[i].age);
            
    }

    printf("================================================\n");
}


// now lets write the function that access that handles a hit

