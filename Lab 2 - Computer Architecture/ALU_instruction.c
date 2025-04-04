// new for A3 added the fault call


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
 * handle_other_inst(): Handles MOV, SWAP, PSW updates, and dispatches single-operand instructions.
 * decode_single_operand(): Executes SRA, RRC, COMP, SWPB, and SXT instructions.
 *
 */


#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"
#include "end_instruction.h"
#include "exception.h"
#include "inturupt.h"
// #define DEBUGCOMP
// #define DEBUG
// #define DEBUGBIT

// This is the array that is going to be used to store the names of the arthametic and
// logical instructions. it is only used when debugging to make sure the poroper instructions 
// are being read
char* arthamatic[Arthanetic_Instruction_Groups][Arthametic_Instruction] = { {"ADD" , "ADDC" ,"SUB", "SUBC"},
																			{"DADD", "CMP", "XOR", "AND"},
																			{"OR", "BIT", "BIC", "BIS"} };


// This function is going to be used to display the Arthametic and logical instructions
// we would need to get the source and the destination from the instruction
// and then we would need to get the R/C and W/B bits from the instruction
// and then we would use the other parts of the opcodes to get the instruction name 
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
	case ADD: case SUB: case SUBC: case ADDC:
		// ADD, ADDC, SUB, SUBC
		// we only need to call one function for the execution of these
		// the PSW gets updated within this function
		execute_ADD(R_C, W_B, SSS, DDD);
		break;

	case DADD:
		execute_DADD(R_C, W_B, SSS, DDD);
		// DADD not implementing rn
		break;

	case CMP: case XOR: case AND: case OR:
		// here we would then call the function to 
		// perfrom the comparison functions
		compare_instructions(R_C, W_B, SSS, DDD);
		break;

	case BIT: case BIC: case BIS:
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
		if (GET_BITS_9_8(Instruction_Register) == SUB) {
			source_val++; 
		}
		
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
		
		destination = destination & LOWER_BYTE_MASK; // masking the higher bit
		source = source & LOWER_BYTE_MASK; // masking the higher bits 

	}

	unsigned short result = FALSE;
	bool not_update_flag = FALSE;
	switch (GET_BITS_11_8(Instruction_Register)) {
	case CMP:
		// comp instruction
		not_update_flag = TRUE;
		result = destination - source;
		break;
	case XOR:
		// xor 
		result = destination ^ source;
		break;
	case AND:
		// and
		result = destination & source;
		break;
	case OR:
		// or
		result = destination | source;
		break;
	default:
		trigger_interrupt(ILLEGAL_INSTR);
		printf("\n\n\n\n can t be here you dreaming\n\n\n");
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

	case BIT_TEST: // Bit test 
		// check if the  bit is set 
#ifdef DEBUGBIT
		printf("\n\Before \n");
		printf("destination : %04x, src : %04x, zero: %d\n ", destination, (1 << source), ZERO);
#endif
		temp = FALSE; // clearing the temp variablee
		temp = 0x02;
		temp = destination & ( 1 << source); 
#ifdef DEBUGBIT
		printf("\n\Between \n");
		printf("temp : %04x\n", temp);
#endif
		// temp = temp & 0x01; 

		ZERO = (temp == FALSE); // this would only update the psw zero register

#ifdef DEBUG

		printf("Bit Test Instruction \n");
		printf("Destination Register: %04X\n", destination);
		printf("Source Register: %04X\n", source);
		printf("Temp: %04X\n", temp);
		printf("Zero: %d\n", ZERO);

#endif
		break;
	case BIC_TEST: // Bit Clear
		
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

	case BIS_TEST: // Bit Set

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
	default:
		trigger_interrupt(ILLEGAL_INSTR);
		break;
	}


}


// this wwill handle the instructions MOV -> CEX in generla 
// Handles MOV, SWAP, PSW updates, and single-operand instructions
void handle_other_inst(void) {

	switch (GET_BIT_9_7(Instruction_Register)) {

	case MOV: // move instruction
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
	case Swap: // SWAP instruction
	{	
		// if the registers are the same that means it is a nop
		// then we dont do anything 
		if (DESTI(Instruction_Register) != Sourc(Instruction_Register)) {

			Destination_Register(DESTI(Instruction_Register)) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);
			Source_Register(Sourc(Instruction_Register), 0) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);
			Destination_Register(DESTI(Instruction_Register)) = Destination_Register(DESTI(Instruction_Register)) ^ Source_Register(Sourc(Instruction_Register), 0);
		}
		break;
	}
	case Single_opand:
		// there could be multiple instructions here so we need to do further analysis
		decode_single_operand();
		break;
	case PSW_UPDATE: {

		unsigned char bit_to_check = GET_BITS_6_4(Instruction_Register);
		
		switch (bit_to_check) {
		case SETPR:
			Set_Priority();
			break;
		case SVC:
			Super_Call();

			break;
		case 2: case 3: case 4: case 5:
			if ((GET_BIT(Instruction_Register, SET_CLR_DECIDE_BIT)) || (GET_BIT(Instruction_Register, SET_CLR_DECIDE_BIT + 1))) {
				handle_update_psw();
			}
			else {
				printf("\n\n\n Illegal instructions not valid \n\n");
			}
			break;
		default:
			trigger_interrupt(ILLEGAL_INSTR);
			break;
		}
		break;
		
	}
	default:
		trigger_interrupt(ILLEGAL_INSTR);
		break;

	}


}

// Decodes and executes single-operand instructions like SRA, RRC, COMP, SWPB, SXT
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

		case SRA: // SRA
			if (!Wo_by) { // word operation
				Destination_Register(DDD) = Destination_Register(DDD) >> 1;
			}
			else { // byte operation
				Destination_Register_Low_Byte(DDD) = Destination_Register_Low_Byte(DDD) >> 1;
			}
			update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);

			break;

		case RRC: // RRC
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

		case COMP: // comp
			if (!Wo_by) { // word operation
				Destination_Register(DDD) = ~Destination_Register(DDD);

			}
			else { // byte operation
				Destination_Register_Low_Byte(DDD) = ~Destination_Register_Low_Byte(DDD);
			}
			update_psw(0, Temp_Register, Destination_Register(DDD), Wo_by, Not_Addition);
			break;

		case SWPB: // swpb
			// for this we need to swap the lower and the higher bytes of the register 
			Destination_Register(DDD) = (Destination_Register(DDD) << 8) | (Destination_Register(DDD) >> 8);
			break;
		case SXT: // sxt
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
		default:
			trigger_interrupt(ILLEGAL_INSTR);
			break;

		}
		


}

void execute_DADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD)
{
	//get source and destination
	unsigned int  source_val = Source_Register(SSS, R_C);
	unsigned short destination_val = Destination_Register(DDD);

	// copy of the old destination 
	unsigned short original_destination_val = destination_val;

	// Extra_add_bit is carry in  bit 
	unsigned char Extra_add_bit = CARRY; 
#ifdef DEBUG
	printf("\nDADD Instruction\n");
	printf("Source: R%1X :  0x%04X\n", SSS, source_val);
	printf("Destination: R%1X : 0x%04X\n", DDD, destination_val);
	printf("Carry-in: %d\n", Extra_add_bit);
#endif

	// vaariable to store  final result 
	unsigned int result = Initilizer;
	// do the initial binary add 
	// do nibble by nibble decimal correction
	unsigned int carry_out = Initilizer;
	if (W_B == WORD){
		unsigned short sum = destination_val + source_val + Extra_add_bit;
		 
		// correction for 4 nibbles 
		result = Initilizer;

		for (int nib = Initilizer; nib < NIB_IN_WORD; nib++){
			unsigned int nibble = ((sum >> (NIB_SIZE * nib)) & NIB_MASK) + carry_out;
			carry_out = Initilizer;

			// If nibble > 9  BCD correction: add 6, set carry for next nibble
			// no need to do  the correction since it is the porgrammers responsibility to make sure
			// these are valid BCD 
			if (nibble > BCD_LIMIT)	{
				nibble += BCD_CORRECTION;
				carry_out = TRUE;
			}
			// Place the corrected nibble back
			result |= (nibble & NIB_MASK) << (NIB_SIZE * nib);
		}


		// Write the corrected result back to the destination
		Destination_Register(DDD) = (unsigned short)(result & 0xFFFF);
	}
	else {
		// 8-bit sum 
		// Only operate on the lower byte of the register 
		unsigned short sum =Destination_Register_Low_Byte(DDD) + (source_val & 0xFF) +  Extra_add_bit;

	
		unsigned int corrected_byte = Initilizer;

		// nibble-by-nibble correction for 2 nibbles
		for (int nib = Initilizer; nib < NIB_IN_BYTE; nib++){
			unsigned int nibble = ((sum >> (NIB_SIZE * nib)) & NIB_MASK) + carry_out;
			carry_out = Initilizer;

			if (nibble > BCD_LIMIT) {
				nibble += BCD_CORRECTION;
				carry_out = TRUE;
			}
			corrected_byte |= (nibble & NIB_MASK) << (NIB_SIZE * nib);
		}




		// Put the corrected low byte back into the Destination register
		// without touching the high byte
		Destination_Register_Low_Byte(DDD) = (corrected_byte & 0xFF);
	}



	// update the PSW 
	update_psw((unsigned short)source_val, original_destination_val,Destination_Register(DDD),W_B,Addition);
	// The final carry_out after the highest nibble goes to CPU carry
	CARRY = carry_out; // setting the carry since it mmight not set it 
#ifdef DEBUG
	printf("Result after DADD correction: 0x%04X\n", Destination_Register(DDD));
	printf("New Carry = %d\n", CARRY);
#endif

}
