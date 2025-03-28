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

typedef enum {
    ADD = 0x00, // Identifying bits for the ADD instruction
    ADDC = 0x01, // Identifying bit for the ADDC instruction
    SUB = 0x02, // Identifying bits for the SUB instruction
    SUBC = 0x03, // Identifying bits for the SUBC instruction
    DADD = 0x04, // Identifying bits for the DADD instruction
    CMP = 0x05, // Identifying bits for the CMP instruction
    XOR = 0x06, // Identifying bits for the XOR instruction
    AND = 0x07, // Identifying bits for the AND instruction
    OR = 0x08, // Identifying bits for the OR instruction
    BIT = 0x09, // Identifying bits for the BIT instruction
    BIC = 0x0A, // Identifying bits for the BIC instruction
    BIS = 0x0B  // Identifying bits for the BIS instruction
} ALU_Instruction;

#define MOV 0x00 // for decodinf the MOV instruction
#define Swap 0X01 // for decodinf the Swap instruction
#define Single_opand 0x02 // for decoding that the single operand instruction has been fdetected
#define PSW_UPDATE 0x03 // for decoding that the PSW update instruction has been detected

#define LOWER_BYTE_MASK 0x00FF // to mask off the lower bute 
#define UPPER_BYTE_MASK 0xFF00 // to mask off the upper byte

#define SRA 0x00 // Identifying bits for the SRA instruction
#define RRC 0x01 // Identifying bits for the RRC instruction
#define COMP 0x02 // Identifying bits for the COMP instruction
#define SWPB 0x03 // Identifying bits for the SWPB instruction
#define SXT 0x04 // Identifying bits for the SXT instruction

// these are the macro used for further description adn bit checkes
#define BIT_TEST 0x01 // this is the bit that is going to be used to check the bit test
#define BIC_TEST 0x02 // this is the bit that is going to be used to check the bic test
#define BIS_TEST 0x03  // this is the bit that is going to be used to check the BIS test

 
#define NIB_SIZE 4 // This is the size of the nibble
#define NIB_IN_WORD 4 // This is the number of nibbles in a word
#define NIB_IN_BYTE 2 // This is the number of nibbles in a byte
#define NIB_MASK 0x0F // This is the mask that is going to be used to get the nibble from the word
#define BCD_LIMIT 9 // This is the limit for BCD number
#define BCD_CORRECTION 6 // This is the correction that is going to be used to convert the BCD number to the binary number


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

extern void decode_single_operand(void); // this would help us carry outh the instruction from SRA  to sxt
extern void execute_DADD(Reg_or_const R_C, Word_Or_Byte W_B, unsigned char SSS, unsigned char DDD); // Executes the DADD instructions 