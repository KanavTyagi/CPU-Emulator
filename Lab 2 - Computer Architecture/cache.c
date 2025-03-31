#include "cache.h"

// Cache state flags (User-controlled)
mapping cache_mapping_mode = ASSOCIATIVE_MAPPING;  // setting the default mapping mode to be associative
write_policy cache_write_policy = WRITE_THROUGH;  // setting the defffault to be write through
cache_line cache_mem[CACHE_SIZE_WORD] = {Initilizer};
int hit_count = Initilizer;  // Number of cache hits
extern int miss_count = Initilizer;// Number of cache misses




// Initialize the cache either at the start
// or whwen a new xme is called
void cache_init() {
    for (int i = Initilizer; i < CACHE_SIZE_WORD; i++) {
        cache_mem[i].address = Initilizer; // Invalid default address
        cache_mem[i].data = (Initilizer) ;     // Clear data
        cache_mem[i].dirty = Initilizer;         // Mark as clean
        cache_mem[i].status = Initilizer;   // Mark as inactive (not valid)
        cache_mem[i].age = CACHE_SIZE_WORD; // set the aage  to be an invalud number 
    }

}

 


// display the cache either as a byte or word
void cache_display() {


    int display_option;
	printf("\n HIT : %d \n MISS : %d \n", hit_count, miss_count);
    printf("\nHow would you like to view the cache?\n");
    printf("1 - Word View\n");
    printf("2 - Byte View\n");

    printf("Enter choice: ");
    scanf("%d", &display_option);

    printf("\n================================================\n");
    printf("CACHE (%s MODE)\n", (display_option == 1) ? "WORD" : "BYTE");
    printf("================================================\n");
    printf("| Index |  Address  |  Data   |  Dirty   |  Active  | AGE | \n");
    printf("------------------------------------------------\n");
    unsigned short efective_size = CACHE_SIZE;
    //unsigned short step = 1;
    //if (display_option == 1) {
    //    step = 2;
    //}
    
    for (int i = 0; i < CACHE_SIZE_WORD; i +=1) {
        printf("|  %2d   |  0x%04X   |", i, cache_mem[i].address);

        if (display_option == 1) {
            printf(" 0x%04X  |", cache_mem[i].data);
        }
        else {
            // BYTE VIEW: split into two bytes
            unsigned short full_word = cache_mem[i].data;
            unsigned char  low_byte  = (unsigned char)( full_word        & MASK_BYTE );
            unsigned char  high_byte = (unsigned char)((full_word >> 8) & MASK_BYTE);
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


// this changes the cache config as needed
void update_cache_config(void) {

    int choice;
    // clear the bufffer 
    while ((getchar() != '\n')) {};

    // prin out the current config 
    printf("Current Mapping: %s | Write Policy: %s\n", 
        cache_mapping_mode == DIRECT_MAPPING ? "Direct" : "Associative",
        cache_write_policy == WRITE_THROUGH ? "Write-Through" : "Write-Back");

    // 
    printf("Change Mapping? (1 = Yes, 0 = No): ");
    if(scanf("%d", &choice) == TRUE && choice == TRUE) {
        printf("0: Direct\n1: Associative\nNew Mapping: ");
        if (scanf("%d", &choice) == TRUE && (choice == FALSE || choice == TRUE)) {
            cache_mapping_mode = (mapping) choice;
            cache_init(); // reset the cache 
        }
           
    }

    while ((getchar() != '\n')) {};
    
    printf("Change Write Policy? (1 = Yes, 0 = No): ");
    if (scanf("%d", &choice) == TRUE && choice == TRUE) {
        printf("0: Write-Through\n1: Write-Back\nNew Policy: ");
        if (scanf("%d", &choice) == TRUE && (choice == FALSE || choice == TRUE)) {
            cache_write_policy = (write_policy)choice;
        }
        cache_init(); // reset the cache

    }

}

