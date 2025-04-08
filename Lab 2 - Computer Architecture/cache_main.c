#include "cache.h"
#include "ALU.h"


//#define DEBUGON
 // CHECO

// the age at the start is going to be set as invalud and when we start filling uo the cahce it is going to be 
// set as 0 adn then increment accordingly
 int max_age = INVALID;

//int max_age = CACHE_SIZE_WORD;

// This function will find the least recently used cache line based on the highest age value.
// If an unused (inactive) cache line is found, it is selected immediately for replacement.
// Returns the index of the line to be replaced.
int find_lru_line() {
	int lru_index = INVALID; // this will be the index of the line to be replaced

	unsigned char min_age = CACHE_SIZE_WORD; // Start with highest possible age

#ifdef DEBUG
	printf("\n Searching for LRU line...\n");
#endif

	// first will look for any empty cache line 
	for (int i = Initilizer; i < CACHE_SIZE_WORD; i++) {
		if (!cache_mem[i].status) {
#ifdef DEBUG
			printf("Found empty cache line at %d\n", i);
#endif
			return i; // Found unused line
		}
		// if not empty then check the age 
		if (cache_mem[i].age <= min_age) {
			min_age = cache_mem[i].age;
			lru_index = i;
		}
	}

#ifdef DEBUG
	printf("unsing line at index %d age = %d\n", lru_index, min_age);
#endif
	return lru_index;
}


// This function will search the entire cache for a line 
// that matches the aligned memory address
// It returns the index of the matching line if found,
// otherwise returns -1 indicating a MISS.
int find_associative_match(unsigned short aligned_addr) {

#ifdef DEBUG
	printf("\nSearching for address: 0x%04X\n", aligned_addr);
#endif

	for (int i = Initilizer; i < CACHE_SIZE_WORD; i++) {
		if (cache_mem[i].status && cache_mem[i].address == aligned_addr) {
#ifdef DEBUG
			printf(" HIT at %d\n", i);
#endif
			return i; // Cache HIT
		}
	}

#ifdef DEBUG
	printf("MISS\n");
#endif
	return INVALID; // MISS
}

// This function will update LRU values such that:
// The accessed line gets the maximum age (most recently used)
// All other valid lines that had a higher age are decremented

void update_lru(int accessed_index) {
	int old_age = cache_mem[accessed_index].age;

	if (old_age == max_age) {
		return;  // Already MRU
	}
	if (old_age == MAX_AGE) {
		old_age = max_age;
	}
#ifdef DEBUGON
	printf("Updating LRU: Accessed index %d (old age = %d)\n", accessed_index, old_age);
#endif

	for (int i = Initilizer; i < CACHE_SIZE_WORD; i++) {
		if (i != accessed_index && cache_mem[i].status) {
			if (cache_mem[i].age > old_age) {
				cache_mem[i].age--;  // Shift older entries down
#ifdef DEBUGON
				printf("Decremented age of line %d to %d\n", i, cache_mem[i].age);
#endif
			}
		}
	}

	// Accessed line becomes MRU ? assign highest age
	//int max_age_now = 0;
	//for (int i = 0; i < CACHE_SIZE_WORD; i++) {
	//	if (cache_mem[i].status && i != accessed_index && cache_mem[i].age > max_age_now) {
	//		max_age_now = cache_mem[i].age;
	//	}
	//}

	cache_mem[accessed_index].age = max_age;

#ifdef DEBUGON
	printf("Set accessed line %d to MRU age = %d\n", accessed_index, cache_mem[accessed_index].age);
#endif
}



// This function will access the cache line 
// data based on the read/write operation
void access_cache_line_data(cache_line* line,unsigned short mar, unsigned short* mbr, Read_Or_Write rdwr,Word_Or_Byte bw)
{
	// READ from cache line
	if (rdwr == READING) {

		// Word operation
		if (bw == WORD) {

			// save the data into the mbr
			*mbr = line->data;
		}
		else {
			// byte operation
			// Byte access: check LSB of mar for high/low byte
			if ((mar & 0x1) == FALSE)
				*mbr = line->data & LOWER_BYTE_MASK;      // Low byte
			else
				*mbr = (line->data >> Byte_Size) & LOWER_BYTE_MASK; // High byte
			}
	}
	// WRITE to cache line
	else {
		if (bw == WORD) {
			// save the data from the mbr 
			line->data = *mbr;
		}
		else {
			// Byte write (preserve the other byte)
			if ((mar & 0x1) == FALSE) {
				// Overwrite low byte only
				line->data = (line->data & UPPER_BYTE_MASK) | (*mbr & LOWER_BYTE_MASK);
			}
			else {
				// Overwrite high byte only
				line->data = (line->data & LOWER_BYTE_MASK) | ((*mbr & LOWER_BYTE_MASK) << Byte_Size);
			}
		}
	}
}



// This function will handle a cache hit
// the age incremented is performed in the associative cache specific functions
// this will be the same for both the direct and associative cache
void handle_cache_hit(cache_line* line, unsigned short mar, unsigned short* mbr,
					Read_Or_Write rdwr, Word_Or_Byte bw)
{
	hit_count++;
#ifdef DEBUG
	printf("CACHE HIT\n");
#endif

	// Access the cache line data read or write
	access_cache_line_data(line, mar, mbr, rdwr, bw);

	// If writing
	if (rdwr == WRITING) {
		// if the write policy is write back then mark the line as dirty
		if (cache_write_policy == WRITE_BACK) {
			line->dirty = TRUE;
		}
		// if the write policy is write through then write to the memory
		else { // WRITE_THROUGH
			bus(mar, mbr, WRITING, bw, );
			line->dirty = FALSE; // Not used in WT
		}
	}
}


// if we have implemented the write back policy then
// if we evict an line with the dirty bit then will neeed to write it to the memoy
// before we evict it and replace it 
void maybe_write_back(cache_line* line)
{	
	// check if line active adn dirty and the write policy is write back
	if (line->status && line->dirty && (cache_write_policy == WRITE_BACK)) {
#ifdef DEBUG
		printf("Evicting dirty line at address 0x%04X (writing back)\n", line->address);
#endif
		// write the data back to the memory
		unsigned short writeback_data = line->data;
		bus(line->address, &writeback_data, WRITING, WORD);
		// clear the dirty bit
		line->dirty = FALSE;
	}
}



// This function will handle a cache miss
// the age incremented is performed in the associative cache specific functions
// this will be the same for both the direct and associative cache
void handle_cache_miss(cache_line* line, int line_index, unsigned short mar, 
					unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw)
{
	miss_count++;
#ifdef DEBUG
	printf("CACHE MISS\n");
#endif

	// check is we need to write back cache line if dirty
	maybe_write_back(line);

	// Align address as we have a word addressable memory for cache 
	unsigned short aligned_addr = mar & ADDR_ALIGN_MASK;

	// Fetch from memory (always fetch a word)
	unsigned short mem_data = Initilizer;
	bus(aligned_addr, &mem_data, READING, WORD);

	// Fill the cache line
	line->address = aligned_addr;
	line->data = mem_data;
	line->status = TRUE;
	line->dirty = FALSE;

#ifdef DEBUG
	printf("Loaded new data: 0x%04X into cache line %d\n", mem_data, line_index);
#endif

	// Now do the actual read or write
	access_cache_line_data(line, mar, mbr, rdwr, bw);

	// Apply policy
	if (cache_write_policy == WRITE_BACK) {
		line->dirty = TRUE;
	}
	else { // WRITE_THROUGH
		bus(mar, mbr, WRITING, bw);
		line->dirty = FALSE;
	}
}


// this finciton will either find the line in the cache wit thee given address or it will 
// look for an empty line depending on the mapping mode 
cache_line* find_or_allocate_line(unsigned short mar, bool* is_hit)
{
	*is_hit = false;

	// Align address
	unsigned short aligned_addr = mar & ADDR_ALIGN_MASK;
	cache_line* line = NULL;

	// DIRECT MAPPING
	if (cache_mapping_mode == DIRECT_MAPPING) {
		int index = HASH_FUNCTION(mar); // get the posible index
		line = &cache_mem[index]; // save the cache line

		// Check if valid and same address
		if (line->status && (line->address == aligned_addr)) {
			*is_hit = true;
#ifdef DEBUG
			printf("HIT at index %d (address 0x%04X)\n", index, line->address);
#endif
		}
		else {
#ifdef DEBUG
			printf("MISS at index %d\n", index);
#endif
		}
		return line;
	}

	// ASSOCIATIVE MAPPING
	else {
		int index = find_associative_match(aligned_addr); // find if the address in cache
		 
		// if mattch found then return the line
		if (index != INVALID) {
			// Found a matching line
			line = &cache_mem[index];
			*is_hit = true;
#ifdef DEBUG
			printf("HIT at index %d address 0x%04X\n", index, line->address);
#endif
			// CHECO
			update_lru(index);
		}
		else {
			if (cache_mapping_mode == ASSOCIATIVE_MAPPING) {
				//update_lru(line_index);
				if (max_age < MAX_AGE) { max_age++; }
			}
			//printf("\n\n\n\n MISSS \n\n\n\n");
			// Not found find the line that is 
			// either empty or goiung to be evicted
			index = find_lru_line();
			line = &cache_mem[index];
#ifdef DEBUG
			printf(" MISS %d\n", index);
#endif
			update_lru(index);
			
		}
		return line;
	}
}

// this is the main cache function that checks the cache depending on the mapping mode
// and then calls the appropriate function to handle the hit or the miss
void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw)
{	
	
	// Find or allocate the appropriate cache line
	bool is_hit = false;
	cache_line* line = find_or_allocate_line(mar, &is_hit);

	// If a HIT, process it
	if (is_hit) {
		//printf("HIT for address 0x%04X\n", mar);
		handle_cache_hit(line, mar, mbr, rdwr, bw);
	}
	// If MISS, handle itaccordingly 
	else {
		//printf("MISS for address 0x%04X\n", mar);
		// get the index of the line we are using pointer arthamatic
		// this lets us get the index as cache_mem is the araay so the pointer
		// to the first element adn the line is a pointer to the nth element
		// so the difference between the two will give us the index
		// https://www.geeksforgeeks.org/pointer-arithmetics-in-c-with-examples/

		int line_index = (int)(line - cache_mem); 
		handle_cache_miss(line, line_index, mar, mbr, rdwr, bw);

		// if Associative update LRU
		
	}

#ifdef DEBUG
	printf("Completed access for address 0x%04X\n", mar);
#endif
}












//void update_lru(int accessed_index) {
//
//	unsigned char accessed_old_age = cache_mem[accessed_index].age;
//
//#ifdef DEBUG
//	printf("index: %d old age = %d\n", accessed_index, accessed_old_age);
//#endif
//
//	for (int i = Initilizer; i < CACHE_SIZE_WORD; i++) {
//		/*if (i == accessed_index || !cache_mem[i].status)
//			continue;*/
//
//		if ((cache_mem[i].age > accessed_old_age) && (i != accessed_index) && cache_mem[i].status) {
//			cache_mem[i].age--; // Shift other recent entries down
//#ifdef DEBUG
//			printf("Decremented age of line %d to %d\n", i, cache_mem[i].age);
//#endif
//		}
//	}
//
//	// Set accessed line to highest possible value (MRU)
//	cache_mem[accessed_index].age = max_age;
//	// CHECO
//	// max_age++;
//	
//
//#ifdef DEBUG
//	printf("Set accessed line %d to age = %d\n", accessed_index, max_age);
//#endif
//}

// working cache bus 

//void cache_bus(unsigned short mar, unsigned short* mbr, Read_Or_Write rdwr, Word_Or_Byte bw) {
//    // Align the address to word boundary (clear lowest bit)
//    unsigned short aligned_addr = mar & 0xFFFE;
//    int index = 0;
//    cache_line* line = NULL;
//    bool is_hit = false;
//
//#ifdef DEBUG
//    printf("\nAccessing memory at address 0x%04X (aligned: 0x%04X)\n", mar, aligned_addr);
//#endif
//
//    // Select mode: DIRECT mapping or ASSOCIATIVE with LRU
//    if (cache_mapping_mode == DIRECT_MAPPING) {
//        // DIRECT MAPPING: index is computed from a hash function.
//        index = HASH_FUNCTION(mar);
//        line = &cache_mem[index];
//        is_hit = (line->status && (line->address == aligned_addr));
//
//#ifdef DEBUG
//        if (is_hit) {
//            printf("[cache_bus][Direct] Cache HIT at index %d (address: 0x%04X)\n", index, line->address);
//        }
//        else {
//            printf("[cache_bus][Direct] Cache MISS at index %d\n", index);
//        }
//#endif
//    }
//    else if (cache_mapping_mode == ASSOCIATIVE_MAPPING) {
//        // ASSOCIATIVE: search entire cache for a matching address.
//        index = find_associative_match(aligned_addr);
//        if (index != -1) {
//            line = &cache_mem[index];
//            is_hit = true;
//#ifdef DEBUG
//            printf("[cache_bus][Associative] Cache HIT at index %d (address: 0x%04X)\n", index, line->address);
//#endif
//            // Update LRU info for the accessed line
//            update_lru(index);
//        }
//        else {
//            // MISS: choose victim using LRU method.
//            is_hit = false;
//            index = find_lru_line();
//            line = &cache_mem[index];
//#ifdef DEBUG
//            printf("[cache_bus][Associative] Cache MISS, replacing line at index %d\n", index);
//#endif
//        }
//    }
//
//    // Process cache hit
//    if (is_hit) {
//        hit_count++;
//#ifdef DEBUG
//        printf("[cache_bus] Processing CACHE HIT\n");
//#endif
//        if (rdwr == READING) {
//            if (bw == WORD) {
//                *mbr = line->data;
//            }
//            else {
//                // Byte read: check low/high byte based on mar LSB
//                if ((mar & 0x1) == 0)
//                    *mbr = line->data & 0x00FF;         // Low byte
//                else
//                    *mbr = (line->data >> 8) & 0x00FF;    // High byte
//            }
//        }
//        else { // WRITING
//            if (bw == WORD) {
//                line->data = *mbr;
//            }
//            else {
//                // Byte write (preserve the other byte)
//                if ((mar & 0x1) == 0)
//                    line->data = (line->data & 0xFF00) | (*mbr & 0x00FF);
//                else
//                    line->data = (line->data & 0x00FF) | ((*mbr & 0x00FF) << 8);
//            }
//            // Mark dirty and/or write-through policy
//            if (cache_write_policy == WRITE_BACK) {
//                line->dirty = TRUE;
//            }
//            else if (cache_write_policy == WRITE_THROUGH) {
//                bus(mar, mbr, WRITING, bw);  // Immediately write to memory
//                line->dirty = FALSE;         // Dirty bit is not used in WT
//            }
//        }
//    }
//    // Process cache miss
//    else {
//        miss_count++;
//
//#ifdef DEBUG
//        printf("[cache_bus] Processing CACHE MISS\n");
//#endif
//        // For write-back, if the victim line is valid and dirty, write it back.
//        if (line->status && line->dirty && (cache_write_policy == WRITE_BACK)) {
//#ifdef DEBUG
//            printf("[cache_bus] Evicting dirty line at index %d (address: 0x%04X), writing back to memory\n", index, line->address);
//#endif
//            unsigned short writeback_data = line->data;
//            bus(line->address, &writeback_data, WRITING, WORD);
//        }
//
//        // Fetch new word from primary memory (always fetch a word because the machine is word based)
//        unsigned short mem_data = 0;
//        bus(aligned_addr, &mem_data, READING, WORD);
//
//        // Update cache line with fetched data
//        line->address = aligned_addr;
//        line->data = mem_data;
//        line->status = TRUE;
//        line->dirty = FALSE;  // freshly loaded data is clean
//
//#ifdef DEBUG
//        printf("[cache_bus] Loaded new data from memory: 0x%04X into cache line at index %d\n", mem_data, index);
//#endif
//
//        // Process the requested access after loading into cache
//        if (rdwr == READING) {
//            if (bw == WORD) {
//                *mbr = line->data;
//            }
//            else {
//                if ((mar & 0x1) == 0)
//                    *mbr = line->data & 0x00FF;
//                else
//                    *mbr = (line->data >> 8) & 0x00FF;
//            }
//        }
//        else { // WRITING on a miss
//            if (bw == WORD) {
//                line->data = *mbr;
//            }
//            else {
//                if ((mar & 0x1) == 0)
//                    line->data = (mem_data & 0xFF00) | (*mbr & 0x00FF);
//                else
//                    line->data = (mem_data & 0x00FF) | ((*mbr & 0x00FF) << 8);
//            }
//            if (cache_write_policy == WRITE_BACK) {
//                line->dirty = TRUE;
//            }
//            else if (cache_write_policy == WRITE_THROUGH) {
//                bus(mar, mbr, WRITING, bw);
//                line->dirty = FALSE;
//            }
//        }
//
//        // In associative mode, update LRU info for the new line
//        if (cache_mapping_mode == ASSOCIATIVE_MAPPING) {
//            update_lru(index);
//        }
//    }
//
//#ifdef DEBUG
//    printf("Completed access for address 0x%04X\n", mar);
//#endif
//}
