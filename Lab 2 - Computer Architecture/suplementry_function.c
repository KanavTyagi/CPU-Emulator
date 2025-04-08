//////////////////////////// No changes from A 1 yet ///////////////////////////////////


/*
 * File Name: supementry_function.c
 * Created: 29th January 2025
 * By: Kanav Tyagi
 *
 * Contains functions responsible for handling user interactions related to program
 * counter manipulation and custom instruction input.
 * read_next_instruction(): Fetches the next instruction from memory, decodes it, and executes if conditions are met.
 * my_sleep_ms(): Delays execution by a specified number of milliseconds
 * Run_CPU(): Runs the program until completion, breakpoint, or Ctrl-C is detected.
 * change_program_counter(): Prompts user for a new PC value and updates if valid.
 * validate_PC(): Checks if a given PC value is even and valid.
 * input_custom_instruction(): Accepts user input of a custom hex instruction and decodes it.
 * sigint_hdlr(): Signal handler for Ctrl-C to stop CPU execution.
 * print_menue(): Prints the user menu
 * setup_breakpoint(): Allows the user to set a breakpoint address.
 * update_register(): Prompts the user to modify a specific CPU register.
 * load_xme(): Loads a new S-Record file into memory and resets CPU state.
 * reset_CPU(): Clears memory and resets all registers to zero (except constants).
 *
 */



#include "Decode.h"
#include "Loader.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "Suplement.h"
#include "end_instruction.h"
#include "device.h"
#include "inturupt.h"
 // uncomment the line below to add a delay in the execcution 
// #define DELAY



//#define DEBUGSLP
// #define RET_DEBUG

 // uncomment the line below to enable debug mode
 // #define DEBUG

// Function to read the next instruction from memory and decode it
// and then update the program counter accordingly
void read_next_instruction() {

    // tail chaain ing here

    // Check 
    if (PC == RETURN_ADDRESS) {
        Tail_chain();
        do {
            PULL_CPU_STATE(); 
            Intrupt_Count--;
            
		} while (Intrupt_Count > Initilizer);
        
#ifdef RET_DEBUG
        printf("Reached the end of ISR\n");
#endif 
    }
    // CHECO 
    else if (ADDRS_CHECK(PC) == FALSE) {
        trigger_interrupt(ILLEGAL_ADDR);
    }
    // Read the instruction from memory
    fetch_instruction();

    // flag to chck the cindition adn see if the instruction
    // needs to be executed or not
    bool Can_conti = check_condi();

    // is the condition is true then we would execute the funntion 
    if (Can_conti) {
        // Check for end of program
        if (Instruction_Register == FALSE) { // If the instruction read is 0x0000 then the program has ended
            printf("End of program.\n"); // Display the end of the program

        }
        else {
            //printf("Instruction read: 0x%04X \n", Instruction_Register); // Display the instruction that is read from the memory
            decode_instruction(); // Call the instruction that Decodes the instruction

        }
    }

}

// Busy-wait for 'seconds' seconds
void my_sleep_ms(unsigned int ms) {

    clock_t start = clock();
    // Calculate how many clock ticks we need to wait
    // CLOCKS_PER_SEC is often 1000 or 1000000 depending on the system.
    clock_t waitTicks = (ms * CLOCKS_PER_SEC) / MS_IN_SEC;

    while ((clock() - start) < waitTicks) {
        // do nothing, just spin
    }

}


void Run_CPU(void) {
    // flag to keep track of the state of execution
    bool stop_exec = FALSE;

    // read the first instruction
    read_next_instruction(); 
    check_timer();
    check_screen();
    check_keyboard();
    Prog_Intru_Contr();

    // we will keep reading till we reach the end of the code 
    // or the stop execution is reached which could be either 
    // the user pressing ctrl c or the breakpoint is reached

    while (Instruction_Register != FALSE && !stop_exec) {
        if (!PSW_SLEEP) {
            if (ctrl_c_fnd) {
                printf("\nControl-C detected stoping execution...\n");
                stop_exec = TRUE;
            }
            else if (PC == breakpoint) {
                printf("Breakpoint reached. stoping execution...\n");
                printf("PC: %04X\n Breakpoint: %04X\n", PC, breakpoint);
                breakpoint = NULL;

                stop_exec = TRUE;
            }
            else {

                read_next_instruction();

#ifdef DELAY
                my_sleep_ms(250);  // Delay 1 second between instructions
#endif
            }

        }


        // check if an intrupt happned and if it did it will be carried out
        // if it isnt high enough priority then it would not
        // and if in sleep it will remain in sleep
#ifdef DEBUGSLP
		if (PSW_SLEEP) {
			printf("CPU is in sleep mode. Waiting for interrupt...\n");
	}
#endif 
        // if Psw is aspleep or not in both cases 
        // chek the devices
        check_timer();
        check_screen();
        check_keyboard();
        Prog_Intru_Contr();
        

    }
}


// This function is going to be used to change the program counter
// by taking the input from the user 
// the program counter should always be even as the memory is word addressable
// if it is invalud  then the program counter would not be updated 
// and we would display an error message and take the user back to the main menue

void change_program_counter() {

    unsigned int new_pc; // Variable to store the new program counter

    printf("Enter new Program Counte: ");
    if (scanf("%x", &new_pc) == TRUE) { // Read a hexadecimal number

        if (validate_PC(new_pc)) {
            PC = new_pc; // Update the Program Counter
            printf("Program Counter updated to: %04X\n", PC); // Display the updated Program Counter
#ifdef DEBUG
            printf("Program Counter: %04X\n", new_pc);
#endif // DEBUG
        }
        // If validate_PC returns false, an error message has already been printed
    }

    else { // Invalid input would take the user back to the main menue 
        printf("Invalid input, Failed Reading\n");
    }

    getchar(); // Clear input buffer
}

// Function to validate the Program Counter (PC)
// Returns true if PC is valid, false otherwise
// making it a seperate function as we would need to validate the program counter in the future
// implementation of some of the function
bool validate_PC(unsigned int new_pc) {
    // CHECO
    // But we would need to check if the program counter is even or odd as the memory is word addressable
    // and the program counter should always be even
    // if it is odd than that would be an invalid input 
    // (not sure if there is a need for having a constant to replace teh number 0  here, so not sure if this is regarded as a magic number or not)
    if (GET_BIT(new_pc, FALSE) != FALSE) { // getting the 0th bit of the new pc to check if it is even or odd if it is odd then this bit would be set
        printf("Invalid input! Program Counter must be even.\n");
#ifdef DEBUG
        printf("Invalid Program Counter: %04X\n", new_pc);
#endif // DEBUG
        return false;
    }
    else {
        return true;
    }

    // we dont need to check for the program counter to be in the range of the memory as the memory 
    // is 64Kib and the program counter is 16 bits so it will roll over and not go out of the memory
}



// Function to input a custom instruction from the user and decode it
void input_custom_instruction() {
    unsigned short instruction_read;

    printf("Enter a custom instruction in hex: ");
    if (scanf("%hx", &Instruction_Register) != TRUE) { // Read a hexadecimal number
        // If that is not a valid input then we would display an error message
        // and the user wwould go back to the main menue
        printf("Invalid input. Please enter a valid hex instruction.\n");
    }
    else { // if the instruction is valid then decode it

#ifdef DEBUG
        printf("Stored custom instruction: 0x%04X\n", Instruction_Register);
#endif

        // Decode the custom instruction entered by the user
        decode_instruction();
    }
    getchar(); // Clear input buffer


}


// this is the function that would be ctrl c software 

void sigint_hdlr() {
    ctrl_c_fnd = TRUE;
    // Reinitialize SIGINT handler
    signal(SIGINT, sigint_hdlr);
}


// print menue 

void print_menue() {


    printf("\n===== MENU =====\n");
    printf("Current Program Counter : %04X\n", PC);
    printf("0. Exit\n");
    printf("1. Run CPU\n");
    printf("2. Input custom instruction\n");
    printf("3. Display memory\n");
    printf("4. Change program counter\n");
    printf("5. Print out the Register\n");
    printf("6. Print the PSW register value\n");
    printf("B or b Set Breakpoint\n");
    printf("R or r Update Register\n");
    printf("M or m Print Menue\n");
    printf("L or l Load new file\n");
    printf("C or c View Cache\n");
    printf("U or u Change cache modes\n");
    printf("d to display Device Port\n");
    printf("v to display IVT\n");
    printf("Enter your choice: ");
}

// Setting break points 


void setup_breakpoint(void) {


    printf("Enter Breakpoint: ");
    if (scanf("%x", &breakpoint) == TRUE) { // Read a hexadecimal number


        printf("Break Point at : %04X\n", breakpoint); // Display the breakpoint

    }
    else { // Invalid input would take the user back to the main menue 
        printf("Invalid input, Failed Reading\n");
    }

    //getchar(); // Clear input buffer
}


void update_register(void) {

    printf("Enter the register number you want to update: ");
    int reg_num;
    if (scanf("%d", &reg_num) == TRUE) { // Read a hexadecimal number

        if (reg_num < FALSE || reg_num > NUM_REGISTERS) {
            printf("Invalid register number. Please enter a number between 0 and 7.\n");
        }
        else {
            printf("Enter the new value for register %d: ", reg_num);
            unsigned short new_value;
            if (scanf("%hx", &new_value) == TRUE) { // Read a hexadecimal number
                Destination_Register(reg_num) = new_value;

                printf("Register %d updated to: %04X\n", reg_num, new_value); // Display the updated Register
            }
            else {
                printf("Invalid input. Please enter a valid hex value.\n");
            }

        }
    }
    else {
        printf("Invalid input. Please enter a valid register number.\n");
    }

    getchar(); // Clear input buffer
}


// Loads another xme file and resets the memory adn the register. 
void load_xme(void) {
    char filename[FILENAME_SIZE];  // Buffer to store the filename
    printf("Enter the S-Record filename: ");
    if (scanf("%255s", filename) != TRUE) { // Limit input to prevent buffer overflow
        printf("Failed to read the filename.\n");
        return;

    }

    reset_CPU();
    if (file_open(filename) == NULL) {

        printf("Failed to process the file: %s\n", filename);
        return;

    }
    ////////////////////////////////////////

    if (Error_Flag == FALSE) {
        // Display the extracted filename and starting address
        printf("Source Filename: %s\n", file_name);
        printf("Starting Address: 0x%04X\n", starting_address);
        // Initialize the Control-C handler 
        ctrl_c_fnd = FALSE;
        signal(SIGINT, sigint_hdlr);
        instruction_menue();
    }
}


// if we lload a new xme then we need to clear the cpu
void reset_CPU(void) {

    // reset all the register to 0
    for (int i = Initilizer; i < NUM_REGISTERS; i++) {
        Register_file.WORD[REGISTER][i] = Initilizer;

    }

    // reset the memory so that the new file can be loaded
    memset(&memory, Initilizer, sizeof(memory));
}