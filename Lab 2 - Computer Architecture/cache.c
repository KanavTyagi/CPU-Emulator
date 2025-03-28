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
        cache_mem[i].data = (0x0000) ;     // Clear data
        cache_mem[i].dirty = 0;         // Mark as clean
        cache_mem[i].status = 0;        // Mark as inactive (not valid)
    }

}

 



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
    printf("| Index |  Address  |  Data   |  Dirty   |  Active  | AGE | \n");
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

        printf("   %s   |   %s   |  %02d  |\n",
            (cache_mem[i].dirty ? "YES " : " NO "),
            (cache_mem[i].status ? "YES " : " NO "),
            cache_mem[i].age);
            
    }

    printf("================================================\n");
}


void update_cache_config(void) {

    int choice;
    while ((getchar() != '\n')) {};

    printf("Current Mapping: %s | Write Policy: %s\n",
        cache_mapping_mode == DIRECT_MAPPING ? "Direct" : "Associative",
        cache_write_policy == WRITE_THROUGH ? "Write-Through" : "Write-Back");

    printf("Change Mapping? (1 = Yes, 0 = No): ");
    if(scanf("%d", &choice) == 1 && choice == 1) {
        printf("0: Direct\n1: Associative\nNew Mapping: ");
        if (scanf("%d", &choice) == 1 && (choice == 0 || choice == 1)) {
            cache_mapping_mode = (mapping) choice;
        }
           
    }

    while ((getchar() != '\n')) {};
    
    printf("Change Write Policy? (1 = Yes, 0 = No): ");
    if (scanf("%d", &choice) == 1 && choice == 1) {
        printf("0: Write-Through\n1: Write-Back\nNew Policy: ");
        if (scanf("%d", &choice) == 1 && (choice == 0 || choice == 1))
            cache_write_policy = (write_policy)choice;
    }


}

// now lets write the function that access that handles a hit

