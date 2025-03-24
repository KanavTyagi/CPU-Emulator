//////////////////////////// No changes from A 1 yet ///////////////////////////////////

/*
 * File Name: fetch.c
 * Created: 29th January 2025
 * By: Kanav Tyagi
 *
 * Contains functions responsible for managing memory access operations, fetching and decoding instructions,
 * and handling user interactions through a menu interface.
 *
 * bus: Handles reading from and writing to memory based on the specified parameters and uses the memory buffer register and memory address register.
 * fetch_instruction: Retrieves the next instruction from memory using the program counter.
 * decode_instruction: Decodes an instruction passed to it and calls the corresponding function to execute the operation.
 * instruction_menu: Presents a menu to the user for interacting with the memory and instructions. 
 *
 */ 


#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "Suplement.h"


// Turn on and off diagnostics 
// #define DEBUG

// To test the instruction output uncomment the line to be able to test the output of the instructions
//#define TESTING

// This function is going to be used to read and write instruction to the memory
// When Fetching instructions 
// mar gets the current PC or the address that needs to be read or written to 
// mbr gets the data from the memory location at mar 
// can access it in word or byte
void bus(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B) {


    // bus would access the memory and then will be 3 Cpu clock Cylcles
	System_Clock += 3; // Increment the system clock by 3 cycles
	// Check if we are reading or writing
	if (R_OR_W == READING) {
		// If we are reading, check whether it's a word or a byte
		if (W_O_B == WORD) {
			// Read a word from memory
			*mbr = memory.word[mar >> 1];
#ifdef DEBUG
			printf("\nRead Word from Memory at address 0x%04X: 0x%04X\n", mar, *mbr);
#endif
			
		}
		else if (W_O_B == BYTE) {
			// Read a byte from memory
			*mbr = memory.byte[mar] & 0x00FF; // Ensure only the lower byte is kept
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
			memory.byte[mar] = *mbr & 0x00FF; // Store only lower 8 bits
#ifdef DEBUG
			printf("Wrote Byte to Memory at address 0x%04X: 0x%02X\n", mar, *mbr);
#endif
			
		}
	}

	
}


// Function to fetch an instruction from memory using the bus function
// As we are fetching instructions we would be reading from the memory 
// The instruction is 2 bytes long so we would read a word from the memory 
// This function stores the value in the instruction register so 
// dfoesnt need to call any other function
void fetch_instruction(void) {
    // Fetching takes 1 clock cycle
	System_Clock++; // Increment the system clock by 1 cycle

    // To Read instruction from memory we would use the bus 
	mar = PC; // Set the memory address register to the program counter
	bus(mar, &mbr, READING, WORD); // Read a word from memory as the instructions are 2 bytes long 
    Instruction_Register = mbr; // Get the instruction that is stored in the memory buffer register
    if (PC < Max_PC) { // If the program counter is at the end of the memory then the program has ended
        PC += Prog_Step;  // Increment program counter by 2 here as this is where we would have read an instruction from the memory 
        // and would need to update the program counter to the next instruction
        // this is going to be for just  the purpose of the lab 2 
        // for the next tasks change this

    }


    // might be unneccassary
    validate_PC(PC); // Validate the program counter after updating it
	
	// Returns the instruction that is read from the memory	return instruction_read; // Return the instruction that is read from the memory
}

// Function to decode an instruction
// This function will take an instruction as input and decode it 
// The instruction passed can be from the memory or a custom instruction that has been entered by the user
void decode_instruction(void) {

	// Decoding an instruction takes 1 clock cycle
    System_Clock++; 
    // Get the top 3 bits of the instruction to decode the first step
	unsigned first3 = GET_TOP3(Instruction_Register);
    
	// Decode the instruction based on the first 3 bits
    switch (first3) {
    
	case 0: // Branch with link instruction is the only instruction in this group
        Execute_BL();
        break;

	case 1: // Branch instructions other the branch with link
        Execute_Branch();
        break;

	case 2: // Arthametic and logical instructions group
        switch (GET_BITS_12_10(Instruction_Register)) {
         // 0 --> 2 are all the add adn the compare instructions 
        case 0:
        case 1:
        case 2:
            DISPLAY_ARTH(); 
            break;
            // case 3 adn case 4 are going to be invalid instructions
            // case 5 is illegal not to be implemented ever
        case 3: // this would perforem the other instruction in the ALu group\\
            // these would be instructions from MOV --> SXT
            handle_other_inst();
            break;
		case 4: // Not needed for A1
            //handle_other_inst(); // Not implemented yet not for lab 3
            break;

        case 6: // LD
            //printf("Load_instruction()\n");
            Load_instruction(); // execute the load instruction
            break;
        case 7:// ST
            printf("Store_instruction()\n"); // execute the store instruction
            Store_instruction();
            break;
        default:
            printf("Invalid Instruction\n");
            printf("0x%04X\n", Instruction_Register); // Display the instruction that is read from the memory
            break;
        };
        break;

	case 3: // these would be the move instructions so we would disaply the instruction for now 
        //printf("Move instruction: 0x%04X\n", Instruction_Register);
        Execute_Move();
        break;

	case 4: // These both would be the LDR
    case 5: 
       // printf("LDR: 0x%04X\n", Instruction_Register);
        Load_instruction();
        break;
	case 6: // These both would be the store instructions and we would not be needed to decode in this lab
	case 7: // so we would just display the instruction
        // printf("STR: 0x%04X\n", Instruction_Register);
        Store_instruction();
        break;
	default: // If the instruction is not in the above groups then it is invalid for our use case 
        printf("Unknown instruction.\n");
		printf("0x%04X\n", Instruction_Register); // Display the instruction that is read from the memory
        break;
    }
	// at this point the instruction has been executed and the system clock WOULD NEED TO be incremented
	System_Clock++; // Increment the system clock by 1 cycle
}

// Main menu function
// This function is going to be used to give the user the menue
// then according to the users choice the appropriate function would be called
void instruction_menue(void) {
    //getchar(); // clear the memory buffer

    int continue_program = TRUE;
    int counting = 0;
    char choice = 0;
    // Initialize the Control-C handler
    ctrl_c_fnd = FALSE;
    signal(SIGINT, sigint_hdlr);

    print_menue();
    // Continuous loop that reads the next instruction every second
    while (continue_program) {
        ctrl_c_fnd = FALSE;
        // Get user choice
        scanf("%c", &choice);

        getchar(); // Clear input buffer

#ifdef DEBUG
        printf("User choice %c\n", choice);
#endif
    switch (choice) {
        case '0': // Exit program
           printf("Exiting...\n");
           continue_program = FALSE;  // Exit loop
           break;
        case 'm': case 'M':
            print_menue();
            break;
        case '1': // Read next instruction from memory
            Run_CPU();
            break;

   	    case '2': // Input custom instruction and decode it
            input_custom_instruction();
            break;

   	    case '3': // Display memory contents
            display_memory();
            break;

   	    case '4': // Change program counter
            change_program_counter();
            break;
   	    case '5': // Print out the Register
   		    print_register_file();
   		    break;

        case '6': // print out the PSW register 
            print_PSW();
            break;

        case 'b': case 'B':
            setup_breakpoint();
            break;
		case 'r': case 'R':
			update_register();
			break;
        case 'l': case 'L':
            printf("\n\n control here \n\n\n");
            load_xme();
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 5.\n");
            break;
    }
	printf("System  Cycles: %d CPU cycles\n", System_Clock);
	printf("Enter M or m to display the menue\n");
    printf("Enter your choice: ");

    }








    //char choice; // User choice
    //int continue_program = TRUE;  // Control flag to make sure we can exit the loop
 //                                 // Would need to be updated in the next tasks 
    //							  // Implement the Ctrl + C to exit the program

 //   while (continue_program) {
 //       if (ctrl_c_fnd) {
 //           printf("\nControl-C detected. Exiting menu...\n");
 //           continue_program = FALSE;
 //           break;
 //       }
 //       // Display Menu
 //       printf("\n===== MENU =====\n");
 //       printf("Current Program Counter : %04X\n", PC);
 //       printf("0. Exit\n");
 //       printf("1. Read next instruction\n");
 //       printf("2. Input custom instruction\n");
 //       printf("3. Display memory\n");
 //       printf("4. Change program counter\n");
 //       printf("5. Print out the Register\n");
 //       printf("6. Print the PSW register value\n");
 //       printf("Enter your choice: ");

 //       // Get user choice
 //       scanf(" %c", &choice);
 //       getchar(); // Clear input buffer
    //	printf("\n");   
 //       // Handle user choice
 //       switch (choice) {
 //       case '0': // Exit program
 //           printf("Exiting...\n");
 //           continue_program = FALSE;  // Exit loop
 //           break;

    //	case '1': // Read next instruction from memory
 //           read_next_instruction();
 //           break;

    //	case '2': // Input custom instruction and decode it
 //           input_custom_instruction();
 //           break;

    //	case '3': // Display memory contents
 //           display_memory();
 //           break;

    //	case '4': // Change program counter
 //           change_program_counter();
 //           break;
    //	case '5': // Print out the Register
    //		print_register_file();
    //		break;
 //       case '6':
 //           print_PSW();
 //           break;
 //       default:
 //           printf("Invalid choice. Please enter a number between 1 and 5.\n");
 //           break;
 //       }
 //   }
}

