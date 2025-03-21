#pragma once
//////////////////////////// No changes from A 1 yet ///////////////////////////////////
/*
 * File Name: ALU_instruction.h
 * Created: 29th January 2025
 * By: Kanav Tyagi
 *
 * This header file defines macros, enums, and function  required for executing
 * Arithmetic Logic Unit (ALU) operations.. 
 */
  
#include "Branch_Inst.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Loader.h"

#define GET_BITS_11_8(x) ( ((x) >> 8) & 0x0F  ) // getting the deciding bits for the first few  Arthamatic instructions 
#define GET_BIT_9_7(x) (((x) >> 7) & 0x07) // getting the deciding bits for the rest of Arthamatic instructions 
#define Dec_Bit_Single_op(x)   ( ((x) >> 3) & 0x7  ) // this can get the 5th to 3rd bit from the value


#define SUB 0x02 // value for the identifying bits for the sub instruction
#define SUBC 0x03 // value for the identifying bits for the subc instruction
#define ADDC 0x01 // value for the identifying bit for the ADDC instruction


// to know when we are dealing with tregister and when using constants 
// from the register file 
typedef enum {
	Registers, // 0
	Constants, // 1
} Reg_or_const;


extern void execute_ADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD); // Executes the ADD ADDC SUB SUBC instructions 
extern void compare_instructions(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD); // Execute the various comp instructions
extern void bit_instructions(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD); // executes the bit instructions 

// Not implemented 
extern void handle_other_inst(void); // handels the rest fo the ALU instructions 

extern void decode_single_operand(void);; // this would help us carry outh the instruction from SRA  to sxt
extern void execute_DADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD); // Executes the DADD instructions 