//////////////////////////// No changes from A 1 yet ///////////////////////////////////


/* 
 * File Name: ALU_instruction.c
 * Created: 29th January 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This file contains functions responsible for executing arithmetic and logical instructions
 * (ALU operations). It extracts operands from the instruction register, processes operations,
 * and updates the Program Status Word (PSW)
 *
 * DISPLAY_ARTH(): Extracts the various variables needed from the instruction register and then calls the needed function
 * execute_ADD(): Executes ADD, ADDC, SUB, SUBC instructions and updates PSW.
 * compare_instructions(): Handles CMP, XOR, AND, OR operations.
 * bit_instructions(): Executes BIT, BIC, and BIS bitwise operations.
 *
 */


#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"



// #define DEBUGCOMP
#define DEBUG

 // This is the array that is going to be used to store the names of the arthametic and logical instructions that are to be used in this lab
char* arthamatic[Arthanetic_Instruction_Groups][Arthametic_Instruction] = { {"ADD" , "ADDC" ,"SUB", "SUBC"},
																			{"DADD", "CMP", "XOR", "AND"},
																			{"OR", "BIT", "BIC", "BIS"} };


// This function is going to be used to display the Arthametic and logical instructions
// we would need to get the source and the destination from the instruction
// and then we would need to get the R/C and W/B bits from the instruction
// and then we would use the other parts of the opcodes to get the instruction name 
// Instruction: ADD 
// R / C: 1
// W / B : 1
// Source : 01
// Destination : A5
void DISPLAY_ARTH(void) {
	// since we would need the following data for almost all of the 
	// ALU instructions we are going to extract theem now
	// adn then pass it onto the functions
	
	unsigned short decide_bits = GET_BITS_11_8(Instruction_Register); // this helps us determine which function to call 
	bool R_C = GET_BIT(Instruction_Register, R_C_BIT); // Getting the R/C bit from the opcode which is saved in bit 7
	bool W_B = GET_BIT(Instruction_Register, W_B_BIT); // Getting the W/B bit from the opcode which is saved in bit 7
	unsigned short SSS = Sourc(Instruction_Register); // Getting the source from the opcode
	unsigned short DDD = DESTI(Instruction_Register); // Getting the destination from the opcode
#ifdef DEBUG

	printf("%c\n", R_C);
	printf("%c\n", W_B);
	printf("BYTE 5-3: %02X\n", Sourc(Instruction_Register));
	printf("BYTE 2-0: %02X\n", DESTI(Instruction_Register));
	printf("BYTE 12 - 10: %02X  9 - 8 : %02X ", GET_BITS_12_10(Instruction_Register), GET_BITS_9_8(Instruction_Register));
	printf("%02X\n", SSS);
	printf("%02X\n", DDD);



	printf("Instruction: %s\n", arthamatic[GET_BITS_12_10(Instruction_Register)][GET_BITS_9_8(Instruction_Register)]);
	printf("R/C: %d\n", R_C);
	printf("W/B: %d\n", W_B);

#endif 

	switch (decide_bits) {
	case 0: case 1: case 2: case 3:
		// ADD, ADDC, SUB, SUBC
		// we only need to call one function for the execution of these
		// the PSW gets updated within this function
		execute_ADD(R_C, W_B, SSS, DDD);
		break;

	case 4:
		execute_DADD(R_C, W_B, SSS, DDD);
		// DADD not implementing rn
		break;

	case 5: case 6: case 7: case 8:
		// here we would then call the function to 
		// perfrom the comparison functions
		compare_instructions(R_C, W_B, SSS, DDD);
		break;

	case 9: case 10: case 11:
		// BIT, BIC, BIS - Bitwise Instructions
		bit_instructions(R_C, W_B, SSS, DDD);
		break;

	default:
		printf("Not defined yet, forget about it please\n");
		break;
	}





}

// the following code would be used to execute the ADD ADDC SUB SUBC functions 
// and we would update the psw within this.  
/// Add addc Tested
/// Sub subc Tested
void execute_ADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD) {
	
	// we would get the value from the register file
	// we would store it in the variable as if it is a subtract then we would need to take the cmplement
	unsigned int source_val = Source_Register(SSS, R_C);


	// we would need to keep track of this as we would use this
	// val to update the value of the psw register. 
	unsigned short Destination_val = Destination_Register(DDD); 
	// we would use this to keep a track of the carry flag and if we need to add 
	// 1 to the compliment when subtracting 
	unsigned char Extra_add_bit = Initilizer;
#ifdef DEBUG
	printf("Source: %1X\n", SSS);
	printf("Destination: %1X\n", DDD);
	printf("BYTE 12 - 10: %02X  9 - 8 : %02X ", GET_BITS_12_10(Instruction_Register), GET_BITS_9_8(Instruction_Register));
	printf("Source val : %04X\n", source_val);
	printf("Destination val: %04X\n", Destination_Register(DDD));
#endif 

	// if it is the SUB or the SUBC then we would need to take the compliment of the 
	// value in the stored bit
	if (GET_BITS_9_8(Instruction_Register) == SUB || GET_BITS_9_8(Instruction_Register) == SUBC){
		source_val = ~source_val;
		
		// we would also need to increment the extra add bit as that
		// would be need to add 1 to make it 2's compliment 
		source_val += 1; 
	}

	// also if the function is ADDC or SUBC then we would also need to take into account the 
	// carry bit. 
	if (GET_BITS_9_8(Instruction_Register) == SUBC || GET_BITS_9_8(Instruction_Register) == ADDC) {
		// now we would need to take into account the carry bit 
		printf("Adding the carry carry is %d and the extra bit is %d", CARRY, Extra_add_bit);
		Extra_add_bit += CARRY;
		printf("\n after updateing \nAdding carry is %d and the extra bit is %d\n", CARRY, Extra_add_bit);
	}
	// if we are doing the instruction on word that is the whole 2 bytes then
	// we would access the register as word
	if (W_B == WORD) {

		// we are going to typecast the source val as a signed short
		Destination_Register(DDD) = Destination_Register(DDD) + (signed short)source_val + Extra_add_bit;

	}
	// implement the byte add logic 
	else {
		//////////////////////////////////
		// will do this on the lower bytes of the register only
		// add the carry here as well and since we are already getting the value of carry
		// in the Extra_add_bit we dont need to vory about it
		Destination_Register_Low_Byte(DDD) = Extra_add_bit + (signed short)source_val + Destination_Register_Low_Byte(DDD);

	}
#ifdef DEBUG
	printf("\n\n After Function being performed \n\n");
	printf("Value that was used as the source : %04X\n", (unsigned short)source_val); 
	printf("Source val R%d : %04X\n", SSS, Source_Register(SSS,REGISTER));
	printf("Destination val R%d: %04X\n", DDD, Destination_Register(DDD));
#endif 

	// now we would need to update the psw registers 
	// we would need to pass the sorurce the original destination registe val
	// and then the result after the calculation
	// and since we are already updating the destination register that would 
	// be the current value of the destination register
	// and we are not using pointers as we dont want the value to be updated 
	update_psw((unsigned short)source_val, Destination_val, Destination_Register(DDD), W_B, Addition);

}

// now we need ti take care of the compare statments 

void compare_instructions(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD) {

	unsigned short destination = Destination_Register(DDD);
	unsigned short source = Source_Register(SSS, R_C);
#ifdef DEBUGCOMP
	printf("\n\nInstruction: %s\n", arthamatic[GET_BITS_12_10(Instruction_Register)][GET_BITS_9_8(Instruction_Register)]);
	printf("R%d : Source: %04X\n", SSS, source);
	printf("R%d : Destination: %04X\n",DDD, destination);

#endif
	// if we are doing the operation on the byte then we would need 
	// to mask the higher bits
	if (W_B == BYTE) {
		
		destination = destination & 0x00FF; // masking the higher bit
		source = source & 0x00FF; // masking the higher bits 

	}

	unsigned short result = FALSE;
	bool not_update_flag = FALSE;
	switch (GET_BITS_11_8(Instruction_Register)) {
	case 5:
		// comp instruction
		not_update_flag = 1;
		result = destination - source;
		break;
	case 6:
		// xor 
		result = destination ^ source;
		break;
	case 7:
		// and
		result = destination & source;
		break;
	case 8:
		// or
		result = destination | source;
		break;
	default:
		printf("\n\n\n\n shits fucked cant be here \n\n\n");
		break;
	}
	// now we would update the psw 
	update_psw(source, destination, result, W_B, Not_Addition);
	if (!not_update_flag) {
		destination = result;
		if (W_B == WORD) {
			Destination_Register(DDD) = destination;
		}
		else {
			Destination_Register_Low_Byte(DDD) = (unsigned char)destination;
		}
	}
#ifdef DEBUGCOMP
	printf("\n\n after proccess \n\n");
	printf("R%d : Source: %04X\n", SSS, source);
	printf("R%d : Destination: %04X\n", DDD, destination);
	printf("Results: %04X\n", result);

#endif
	
}



//  here we would now execute the bit operations
// they have been grouped together as they need 
// the modifed source to be executed
// there are 3 instruction in this family and those are 
void bit_instructions(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD) {
	// first wee wold perfform the bit set and th bit clear insttructions
	// as theey would modify the destination registor
	unsigned short destination = Destination_Register(DDD);
	unsigned short source = Source_Register(SSS, R_C);

	unsigned short temp = destination;
	switch (GET_BITS_9_8(Instruction_Register)) {

	case 1: // Bit test 
		// check if the  bit is set 
		temp = destination & (1 << source);
		ZERO = (temp == FALSE); // this would only update the psw zero register
		break;
	case 2: // Bit Clear
		
		if (W_B) {
			Destination_Register_Low_Byte(DDD) = Destination_Register_Low_Byte(DDD) & ~(1 << Source_Register(SSS, R_C)); // perform the operation
		}
		else {
			Destination_Register(DDD) = Destination_Register(DDD) & ~(1 << Source_Register(SSS, R_C)); // perform the operation
		}
		// since the destination has been modified we would pass it as the result and the temp 
		// that holds the original val of destinations as the destination
		update_psw(source, temp, Destination_Register(DDD), W_B, Not_Addition);
		break;

	case 3: // Bit Set

		if(W_B) {
			Destination_Register_Low_Byte(DDD) = Destination_Register_Low_Byte(DDD) | (1 << Source_Register(SSS, R_C));// perform the operation
		}
		else {
			Destination_Register(DDD) = Destination_Register(DDD) | (1 << Source_Register(SSS, R_C)); // perform the operation
		}

		// since the destination has been modified we would pass it as the result and the temp 
		// that holds the original val of destinations as the destination
		update_psw(source, temp, Destination_Register(DDD), W_B, Not_Addition);
		break;
	}


}


// this wwill handle the instructions MOV -> CEX in generla 
// but for A1 only need till sxt

void handle_other_inst(void) {

	switch (GET_BIT_9_7(Instruction_Register)) {

	case 0: // move instruction
	{
		bool Wo_by = GET_BIT(Instruction_Register, 6);


		if (Wo_by) {
			// if it is a byte operations then we would
			// only change the low byte
#ifdef DEBUG
			printf("Before the move byte\n");
			printf("Destination R%d: %04X\n", DESTI(Instruction_Register), Destination_Register_Low_Byte(DESTI(Instruction_Register)));
			printf("Source Register R%d: %04X\n", Sourc(Instruction_Register), Source_Register(Sourc(Instruction_Register), 0));

#endif
			Destination_Register_Low_Byte(DESTI(Instruction_Register)) = (unsigned char)Source_Register(Sourc(Instruction_Register), 0);
#ifdef DEBUG
			printf("After the move byte\n");
			printf("Destination R%d: %02X\n", DESTI(Instruction_Register), Destination_Register_Low_Byte(DESTI(Instruction_Register)));
			printf("Source R%d: %02X\n", Sourc(Instruction_Register), (unsigned char)Source_Register(Sourc(Instruction_Register), 0));

#endif
			Destination_Register_Low_Byte(DESTI(Instruction_Register)) = (unsigned char)Source_Register(Sourc(Instruction_Register), 0);

		}
		else {
			// if it is a word operation then we would update the whole register
#ifdef DEBUG
			printf("Before the move word\n");
			printf("Destination R%d: %04X\n", DESTI(Instruction_Register) ,Destination_Register(DESTI(Instruction_Register)));
			printf("Source  R%d: %04X\n", Sourc(Instruction_Register), Source_Register(Sourc(Instruction_Register),0));

#endif
			Destination_Register(DESTI(Instruction_Register)) = Source_Register(Sourc(Instruction_Register),0);
#ifdef DEBUG
			printf("After the move word\n");
			printf("Destination R%d: %04X\n", DESTI(Instruction_Register), Destination_Register(DESTI(Instruction_Register)));
			printf("Source R%d: %04X\n", Sourc(Instruction_Register), Source_Register(Sourc(Instruction_Register), 0));

#endif
		}
		break;

	}
	case 1: // SWAP instruction
	{

		Destination_Register(DESTI(Instruction_Register)) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);
		Source_Register(Sourc(Instruction_Register), 0) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);

		Destination_Register(DESTI(Instruction_Register)) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);

		break;
	}
	case 2:
		// there could be multiple instructions here so we need to do further analysis
		decode_single_operand();
	case 3:
		printf("\n\n\nIllegal instructions not valid \n\n");
		break;




	}


}


void decode_single_operand(void) {

	// so the first thing we need to do is 
	// to get which is the destination register 
	// some of these instruction can also be eith er word or byte so we would also need to determine that 

	unsigned char DDD = DESTI(Instruction_Register);
	bool Wo_by = GET_BIT(Instruction_Register, W_B_BIT);
	Temp_Register = Destination_Register(DDD);
	// these instruction can be determined through the bits 5 to 3
	// we are reusing the getting the 
	unsigned char decide_bits = Dec_Bit_Single_op(Instruction_Register);

	switch (decide_bits) {

	case 0: // SRA
		if (!Wo_by) { // word operation
			Destination_Register(DDD) = Destination_Register(DDD) >> 1;
		}
		else { // byte operation
			Destination_Register_Low_Byte(DDD) = Destination_Register_Low_Byte(DDD) >> 1;
		}
		update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);

		break;

	case 1: // RRC
	{
		// the carry would be the lsb of the register
		bool old_Carry = CARRY;
		CARRY = GET_BIT(Destination_Register(DDD), 0);
		unsigned char carry_pos = 0;

		if (!Wo_by) { // word operation
			carry_pos = 15;

			Destination_Register(DDD) = (Destination_Register(DDD) >> 1) | (old_Carry << carry_pos);
		}
		else { // byte operation
			carry_pos = 7;
			Destination_Register_Low_Byte(DDD) = (Destination_Register_Low_Byte(DDD) >> 1) | (old_Carry << carry_pos);

		}
		update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);
		break;
	}

	case 2: // comp
		if (!Wo_by) { // word operation
			Destination_Register(DDD) = ~Destination_Register(DDD);

		}
		else { // byte operation
			Destination_Register_Low_Byte(DDD) = ~Destination_Register_Low_Byte(DDD);
		}
		update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);
		break;

	case 3: // swpb
		// for this we need to swap the lower and the higher bytes of the register 
		Destination_Register(DDD) = (Destination_Register(DDD) << 8) | (Destination_Register(DDD) >> 8);
		break;
	case 4: // sxt
	{

		// check the bit 7 so see if it a positive or a negative	
		bool check_bit = GET_BIT(Destination_Register(DDD), 7);

		if (check_bit) {
			// if it is negative then we would need to extend the sign
			// we would need to set the higher bits to 1
			Destination_Register(DDD) = Destination_Register(DDD) | 0xFF00;
		}
		else {
			// if it is positive then we would need to extend the sign
			// we would need to set the higher bits to 0
			Destination_Register(DDD) = Destination_Register(DDD) & 0x00FF;
		}
		update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);
		break;
	}
	}




}

void execute_DADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD)
{
	//Fetch source and destination
	unsigned int  source_val = Source_Register(SSS, R_C);
	unsigned short destination_val = Destination_Register(DDD);

	// Keep a copy of the old destination for PSW updates
	unsigned short original_destination_val = destination_val;

	// Extra_add_bit is your ‘carry-in’ bit for DADD
	// which should come from the existing CPU state (CARRY) if your architecture
	// says DADD uses the C bit as input.
	unsigned char Extra_add_bit = CARRY; // or however you track carry-in
#ifdef DEBUG
	printf("\n--- DADD Instruction ---\n");
	printf("Source: R%1X -> 0x%04X\n", SSS, source_val);
	printf("Destination: R%1X -> 0x%04X\n", DDD, destination_val);
	printf("Carry-in: %d\n", Extra_add_bit);
#endif

	// We will store our final result here
	unsigned int result = 0;
	// We do the initial binary add, but do not store it in the register yet
	// We'll do nibble-by-nibble decimal correction on 'sum'.
	if (W_B == WORD)
	{
		// 16-bit sum
		unsigned int sum = (unsigned int)destination_val
			+ (unsigned int)source_val
			+ (unsigned int)Extra_add_bit;

		// nibble-by-nibble correction for 4 nibbles (16 bits)
		unsigned int carry_out = 0;
		result = 0;

		for (int nib = 0; nib < 4; nib++)
		{
			unsigned int nibble = ((sum >> (4 * nib)) & 0xF) + carry_out;
			carry_out = 0;

			// If nibble > 9 => BCD correction: add 6, set carry for next nibble
			if (nibble > 9)
			{
				nibble += 6;
				carry_out = 1;
			}
			// Place the corrected nibble back
			result |= (nibble & 0xF) << (4 * nib);
		}

		// The final carry_out after the highest nibble goes to the CPU carry bit
		CARRY = carry_out;

		// Write the corrected result back to the destination
		Destination_Register(DDD) = (unsigned short)(result & 0xFFFF);
	}
	else
	{
		// 8-bit sum (Byte)
		// Only operate on the lower byte of the register for MSP430 byte ops
		unsigned int sum = (unsigned int)(Destination_Register_Low_Byte(DDD))
			+ (unsigned int)(source_val & 0xFF)
			+ (unsigned int)Extra_add_bit;

		unsigned int carry_out = 0;
		unsigned int corrected_byte = 0;

		// nibble-by-nibble correction for 2 nibbles (8 bits)
		for (int nib = 0; nib < 2; nib++)
		{
			unsigned int nibble = ((sum >> (4 * nib)) & 0xF) + carry_out;
			carry_out = 0;

			if (nibble > 9)
			{
				nibble += 6;
				carry_out = 1;
			}
			corrected_byte |= (nibble & 0xF) << (4 * nib);
		}

		// The final carry_out after the highest nibble goes to CPU carry
		CARRY = carry_out;

		// Put the corrected low byte back into the Destination register
		// without touching the high byte
		Destination_Register_Low_Byte(DDD) = (unsigned char)(corrected_byte & 0xFF);
	}

#ifdef DEBUG
	printf("Result after DADD correction: 0x%04X\n", Destination_Register(DDD));
	printf("New Carry = %d\n", CARRY);
#endif

	// Finally, update the remaining flags in PSW (Z, N, V, etc.) 
	// The MSP430 sets these flags based on the *binary* result or simply ensures
	// consistency with BCD addition. Adjust as your emulator requires.
	// Here, we pass:
	//   source_val,
	//   original_destination_val,
	//   new destination (the corrected decimal result),
	//   W_B,
	//   and an "Addition" indicator if your code needs that.
	update_psw((unsigned short)source_val,
		original_destination_val,
		Destination_Register(DDD),
		W_B,
		Addition);

}
