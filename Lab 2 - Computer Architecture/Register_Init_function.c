//////////////////////////// No changes from A 1 yet ///////////////////////////////////

/*
 * File Name: register_Init_Function.c
 * Created: 31st January 2025
 * By: Kanav Tyagi
 *
 * This file contains functions related to register file operations and PSW
 * 
 * print_register_file(): Prints the contents of the register file.
 * print_PSW(): Displays the status flags (Carry, Zero, Negative, Overflow).
 * update_psw(): Updates the Program Status Word (PSW) based on operation results.
 * Load_instruction(): Handles memory load operations (LD and LDR instructions).
 * Execute_Move(): Executes move operations (MOVL, MOVLZ, MOVLS, MOVH).
 * Store_instruction(): Handles memory store operations (ST and STR instructions).
 */

 

#include "Decode.h"
#include "Loader.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"
#include "Cache.h"

 // Uncomment the following line to enable DEBUG mode
 // #define DEBUG

// uncomment the following to print the registers in the bytes format
// #define Chk_Mem_Bytes

// uncomment this to debug the PSW
// #define DEBUGPSW

// initialize the truth table for the carry adn overflow bits 
unsigned carry[2][2][2] = { 0, 0, 1, 0, 1, 0, 1, 1 };
unsigned overflow[2][2][2] = { 0, 1, 0, 0, 0, 0, 1, 0 };

// Initialize the register file
regis_file Register_file = {
		.WORD = {
			{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 }, // Registers being initialized to 0
			{ 0x0000, 0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0xFFFF }  // Constants getting the constant value 
		}
};

// This is the temp register that is going to be used later 
unsigned short Temp_Register = Initilizer;

PSW psw = { Initilizer }; // Initialize the program status word to be all zeros
// all flags are set to false  

// This is the function that is going to be used to print the register file
void print_register_file(void) {

	for (int i = 0; i < NUM_REGISTERS; i++) {
		printf("Register %d: 0x%04X\n", i, Register_file.WORD[0][i]);
	}
#ifdef Chk_Mem_Bytes
	for (int i = 0; i < NUM_REGISTERS * 2; i++) {
		printf("Register %d: 0x%02X\n", i / 2, Register_file.BYTE[0][i]);
	}
#endif
}

// this would print the PSW flags 
void print_PSW(void) {
	printf("Carry : %d\n", CARRY);
	printf("Zero :  %d\n", ZERO);
	printf("Neagative :  %d\n", NEGATIVE);
	printf("OverFlow :  %d\n", OverFlow);
	printf("CURRENT PRIOTIY : %d\n", CUR_PRI);
	printf("OLD PRIOTIY : % d\n", PREV_PRI);
}



// this function would be used to update the psw register 
// it wil get the value of the registers and the results it would
// use the truth table to to update the rgisters 
// would check which flags to uodate depeneding on the operation

// this function has been provided by the professor and modified to fit my use case 
void update_psw(unsigned short src, unsigned short dst, unsigned short res,
	unsigned short wb, Add_OR_Comp Add_comp)
{
	/*
	 - Update the PSW bits (V, N, Z, C)
	 - Using src, dst, and res values and whether word or byte
	 - ADD, ADDC, SUB, and SUBC
	*/
	
	unsigned short mss, msd, msr; /* Most significant src, dst, and res bits */

	if (wb == WORD)
	{
		mss = B15(src);
		msd = B15(dst);
		msr = B15(res);
	}
	else /* Byte */
	{
		mss = B7(src);
		msd = B7(dst);
		msr = B7(res);
		res &= 0x00FF;	/* Mask high byte for 'z' check */
	}
	// the zero and the negative flags would be needed to set in all cases 
	/* Zero */
	ZERO = (res == FALSE);

	/* Negative */
	NEGATIVE = (msr == TRUE);

	// we would only need to update the overflow and carry flags if we are doing
	// the addidtion operations
	if (Add_comp == Addition) {
		/* oVerflow */
		OverFlow = overflow[mss][msd][msr];
		/* Carry */
		CARRY = carry[mss][msd][msr];

	}
#ifdef DEBUGPSW
	printf("Carry : %d\n", CARRY);
	printf("Zero :  %d\n", ZERO);
	printf("Neagative :  %d\n", NEGATIVE);
	printf("OverFlow :  %d\n", OverFlow);
#endif
	
}


// This is the function that is going to be used to load data into the memory
// this is going to get the data from the memry address stored in the SSS(543)
// and then load it into the memory location specifed in the DDD(210)
// can also update the value in the register as it can be used for indexed addressing
// allows pre pose increment and decrement of teh source only 
void Load_instruction(void) {

	// first we need to get the source and destination register

	unsigned short SSS = GET_SSS(Instruction_Register); // This is the source register index from the regoster file
	unsigned short DDD = GET_DDD(Instruction_Register); // This is the destination register index from the register file
	// now we could access the refgister using the  macros we have
#ifdef DEBUG
	printf("\n At function start\n");
	printf("Source Register R%d :  , %04X\n", SSS, Source_Register(SSS, REGISTER));
	printf("Destination Register R%d : %04X\n", DDD, Destination_Register(DDD));
	printf("Memory at source is : %04X \n", MEMORY_WORD(Source_Register(SSS, REGISTER)));
	printf("Memory at Destination is : %04X \n", MEMORY_WORD(Destination_Register(DDD, REGISTER)));

#endif
	// Extract instruction type: LD or LDR
	bool is_LDR = GET_BIT(Instruction_Register, 15);  // Bit 15 differentiates LDR from LD

	bool prepose = FALSE; // This is the flag that is going to be used to check if the prepose bit is set
	bool decrement = FALSE; // This is the flag that is going to be used to check if the decrement bit is set
	bool increment = FALSE; // This is the flag that is going to be used to check if the increment bit is set
	unsigned short offset = FALSE; // for getting the offset if we are dealing with he LDR function
	// only need the following if we are performing the LD function
	if (!is_LDR) {
		// getting the bits into the variables
		// so we dont have to keep on checking the bits again and again using the macro 
		prepose = GET_BIT(Instruction_Register, PRPO); // This is the flag that is going to be used to check if the prepose bit is set
		decrement = GET_BIT(Instruction_Register, DEC); // This is the flag that is going to be used to check if the decrement bit is set
		increment = GET_BIT(Instruction_Register, INC); // This is the flag that is going to be used to check if the increment bit is set
}
	// if we are doing the LDR then we need to get the offset and also sign extend it 
	else {
		offset = GET_RELATIVE_OFFSET(Instruction_Register);
		if (offset & 0x40) {
			offset |= 0xFF80; // Sign extension (7-bit to 16-bit)
#ifdef DEBUG
			printf("Offset: %d\n", (signed short) offset);
#endif
		}
	


	}
	// Determine the step size based on word (2) or byte (1) operation
	unsigned short step_size = (GET_BIT(Instruction_Register, W_B_BIT) == BYTE) ? Byte_Size : WORD_SIZE;

#ifdef DEBUG
	printf("Prepose: %d\n", prepose);
	printf("Decrement: %d\n", decrement);
	printf("Increment: %d\n", increment);
	printf("Offset: %d\n", offset);
	printf("Step Size: %d\n", step_size);
#endif

	// if the prpose is set it would mean that we are looking for a pre increment or decrement 
	// so we would have to increment or decrement it before we can use it
	// only need to do this if we are performing the LD function
	if (prepose && !is_LDR) {

		// in this we know for sure that we are going to be using the registers as indexed addressing so will not use constants
		// we would have to increment or decrement the register before we can use it
		// we can only increment or decrement the source register
		// if we check the increment adn it is false then that would mean the decrement bit is set so we would
		// decrement the register SSS by multiplying the step size by -1 
		Source_Register(SSS, REGISTER) += (increment ? step_size : ( -1 * step_size));
#ifdef DEBUG
		printf("Source Register R%d :  , %04X\n", SSS, Source_Register(SSS, REGISTER));
		printf("Destination Register R%d : %04X\n", DDD, Destination_Register(DDD));
#endif
	}

#ifdef DEBUG
	printf("\n Before memory access \n");
	printf("Memory at source is : %04X \n", MEMORY_WORD(Source_Register(SSS, REGISTER)));
	printf("Memory at Destination is : %04X \n", MEMORY_WORD(Destination_Register(DDD, REGISTER)));
#endif 

	// now we would implement the load instruction
	// if there is an post increment or decrement then we would have to increment or decrement
	// the register after we have used it
	// so we would do that after the instruction has been performed

	if (GET_BIT(Instruction_Register, W_B_BIT) == WORD) {
		// if the W/B bit is set then we would have to load a word from the memory
		// we would have to get the word from the memory and then load it into the destination register
		mar = Source_Register(SSS, REGISTER) + offset;

		//cache_bus(mar, &mbr, READING, GET_BIT(Instruction_Register, W_B_BIT));
		bus(mar, &mbr, READING, GET_BIT(Instruction_Register, W_B_BIT), TRUE);

		Destination_Register(DDD) = mbr;
		
	}
	else if (GET_BIT(Instruction_Register, W_B_BIT) == BYTE) {
		// if the W/B bit is  set then we would have to load a byte from the memory
		// we would have to get the byte from the memory and then load it into the destination register
		mar = Source_Register(SSS, REGISTER) + offset;

		//cache_bus(mar, &mbr, READING, GET_BIT(Instruction_Register, W_B_BIT));
		bus(mar, &mbr, READING, GET_BIT(Instruction_Register, W_B_BIT), TRUE);
		Destination_Register_Low_Byte(DDD) = mbr;

	}

	// now we would check if we want to do the post increment or decrement
	if (!prepose && !is_LDR) {
		// in this there is chance that there is no change 
		// so what we would do is directly add the increment and the decrement bit
		// if either of them is set then this would increment or decrement the register
		// if neither is set then this would not do anything
#ifdef DEBUG
		printf("\n before post increment or decrement  \n");
		printf("Source Register R%d : %04X\n", SSS, Source_Register(SSS, REGISTER));
		printf("Memory at source is : %04X \n", MEMORY_WORD(Source_Register(SSS, REGISTER)));
#endif 	
		Source_Register(SSS, REGISTER) += (increment - decrement) * step_size;
#ifdef DEBUG
		printf("\n after post increment or decrement  \n");
		printf("Source Register R%d : %04X\n", SSS, Source_Register(SSS, REGISTER));
		printf("Memory at source is : %04X \n", MEMORY_WORD(Source_Register(SSS, REGISTER)));
#endif 
	}
#ifdef DEBUG
	printf("\n function Ended \n");
	printf("Source Register R%d : %04X\n", SSS, Source_Register(SSS, REGISTER));
	printf("Destination Register R%d : %04X\n", DDD, Destination_Register(DDD));
	printf("Memory at source is : %04X \n", MEMORY_WORD(Source_Register(SSS, REGISTER)));
	printf("Memory at Destination is : %04X \n", MEMORY_WORD(Destination_Register(DDD, REGISTER)));
#endif 
}
// now we would need to implement the move instruction

void Execute_Move(void) {
	// first we would need to get the destination register
	unsigned short DDD = GET_DDD(Instruction_Register); // This is the destination register index from the register file
	// now we could access the refgister using the  macros we have

#ifdef DEBUG
	// print to check if the right regoster is being used
	printf("Value Read : %d\n", MOVE_OP_BITS(Instruction_Register));
	printf("Before Moving\n");
	printf("Destination Register R%d : %04X\n", DDD, Destination_Register(DDD));
#endif
	//  now we need to extarct the value from the instruction
	unsigned char value = GET_MOVE_VALUE(Instruction_Register);


	// we would get the bits that would tell us what move fucntion we are dealing with 
	switch (MOVE_OP_BITS(Instruction_Register)) {
		// since we are going to be modifying the bytes then we would access the memory as byte

	case MOVL: // the highbbyte would be unchanged and the lower byte will be modified
		Destination_Register_Low_Byte(DDD) = value; // changing the low byte 
		break;

	case MOVLZ: // the high byte woul be cleared and the lower byte modified
		Destination_Register_Low_Byte(DDD) = value;
		Destination_Register_High_Byte(DDD) = HIGH_BYTE_CLEAR; // this would make the higher bits 0 and the loweer would still be the updated value 

		break;

	case MOVLS: // the high byte would be set and the low would be modified
		Destination_Register_Low_Byte(DDD) = value;
		Destination_Register_High_Byte(DDD) = HIGH_BYTE_SET; // this would make the higher bits 1 and the loweer would still be the updated value 
		break;

	case MOVH: // the high byte modified and the lowerbyte unchanged
		Destination_Register_High_Byte(DDD) = value;
		break;
	};
#ifdef DEBUG
	// print to check if the right regoster is being used
	printf("after Moving\n");
	printf("Destination Register R%d : %04X\n", DDD, Destination_Register(DDD));
#endif

}


// this would be used to execcute the Store adn the store relative instruction
void Store_instruction(void) {
	// For store, the source register holds the data to be stored,
	// and the destination register provides the memory address.
	unsigned short SRC = GET_SSS(Instruction_Register);  // Source register: data to store
	unsigned short DDD = GET_DDD(Instruction_Register);  // Destination register: base address

#ifdef DEBUG
	printf("\nAt Store_instruction function start\n");
	printf("Source Register R%d: %04X\n", SRC, Source_Register(SRC, REGISTER));
	printf("Destination Register R%d: %04X\n", DDD, Destination_Register(DDD, REGISTER));
	printf("Memory at destination is: %04X\n", MEMORY_WORD(Destination_Register(DDD, REGISTER)));
#endif

	// Determine instruction type: ST (non-relative) vs. STR (relative)
	bool is_STR = GET_BIT(Instruction_Register, 15);  // If set, this is a store relative

	bool prepose = FALSE;      // Indicates pre-indexing
	bool decrement = FALSE;    // Indicates a decrement operation
	bool increment = FALSE;    // Indicates an increment operation
	unsigned short offset = 0; // Offset for relative addressing

	if (!is_STR) {
		// Indexed addressing for ST: extract prepose, decrement, and increment bits
		prepose = GET_BIT(Instruction_Register, PRPO);
		decrement = GET_BIT(Instruction_Register, DEC);
		increment = GET_BIT(Instruction_Register, INC);
	}
	else {
		// For store relative (STR), get and sign‑extend the 7‑bit offset
		offset = GET_RELATIVE_OFFSET(Instruction_Register);
		if (offset & 0x40) {
			offset |= 0xFF80;  // Sign extension from 7-bit to 16-bit
#ifdef DEBUG
			printf("Offset: %d\n", (signed short)offset);
#endif
		}
	}

	// Determine the step size: either a byte or word operation
	unsigned short step_size = (GET_BIT(Instruction_Register, W_B_BIT) == BYTE) ? Byte_Size : WORD_SIZE;

	// If pre-indexing is used, adjust the destination register (memory address) before accessing memory.
	if (prepose && !is_STR) {
		// When pre-indexing, update the destination register by adding (or subtracting) step_size.
		Destination_Register(DDD, REGISTER) += (increment ? step_size : (-1 * step_size));
#ifdef DEBUG
		printf("Destination Register R%d after pre-indexing: %04X\n", DDD, Destination_Register(DDD, REGISTER));
#endif
	}

	// Compute the effective memory address: base address plus any relative offset.
	unsigned short effective_address = Destination_Register(DDD, REGISTER) + offset;
	mar = effective_address;  // Set the Memory Address Register

#ifdef DEBUG
	printf("\nBefore bus access in Store_instruction\n");
	printf("Effective Memory Address: 0x%04X\n", mar);
	printf("Memory at effective address before store: %04X\n", MEMORY_WORD(effective_address));
#endif

	// Perform the store operation using the bus.
	// For a word operation, store the entire 16-bit content of the source register.
	// For a byte operation, store only the low byte.
	if (GET_BIT(Instruction_Register, W_B_BIT) == WORD) {
		unsigned short data = Source_Register(SRC, REGISTER);

		//cache_bus(mar, &data, WRITING, WORD);
		bus(mar, &data, WRITING, WORD, TRUE);
	}
	else if (GET_BIT(Instruction_Register, W_B_BIT) == BYTE) {
		unsigned short data = Source_Register(SRC, REGISTER) & 0x00FF;
		//cache_bus(mar, &data, WRITING, BYTE);
		bus(mar, &data, WRITING, BYTE, TRUE);
	}

	// If using post-indexing (i.e. not pre-indexed and not relative addressing),
	// update the destination register after the store.
	if (!prepose && !is_STR) {
		Destination_Register(DDD, REGISTER) += (increment - decrement) * step_size;
#ifdef DEBUG
		printf("Destination Register R%d after post-indexing: %04X\n", DDD, Destination_Register(DDD, REGISTER));
#endif
	}

#ifdef DEBUG
	printf("\nEnd of Store_instruction\n");
	printf("Source Register R%d: %04X\n", SRC, Source_Register(SRC, REGISTER));
	printf("Destination Register R%d: %04X\n", DDD, Destination_Register(DDD, REGISTER));
	printf("Memory at effective address (0x%04X) after store: %04X\n", mar, MEMORY_WORD(effective_address));
#endif
}

