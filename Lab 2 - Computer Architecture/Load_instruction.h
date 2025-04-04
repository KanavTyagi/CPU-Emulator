#pragma once
//////////////////////////// No changes from A 1 yet ///////////////////////////////////
/*
 * File Name: register_file.h
 * Created:  1st feb 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This header file declares :
 *
 * Macros for extracting instruction fields, accessing registers, and memory.
 * Definitions for program counter (PC), stack pointer (SP), and link register (LR).
 * Macros for handling move instructions and flag updates.
 * Truth tables for determining carry and overflow conditions.
 * Enum types for move instruction variants and arithmetic operations.
 */


#include "Loader.h"
#include "Decode.h"

#define GET_SSS(x)   ( ((x) >> 3) & 0x7  ) // This is the macro that is going to be used to get the source register
#define GET_DDD(x)   ( ((x) >> 0) & 0x7  ) // This is the macro that is going to be used to get the destination register
#define Source_Register(x,n) Register_file.WORD[n][x] // This is the macro that is going to be used to get the source register
#define Destination_Register(x) Register_file.WORD[0][x] // This is the macro that is going to be used to get the destination register
#define Destination_Register_High_Byte(x) Register_file.BYTE[0][(x * 2) + 1] // we would use this to access the higher byte of a register
#define Destination_Register_Low_Byte(x) Register_file.BYTE[0][(x * 2) + 0] // this would give us the lower byte of the register
#define MEMORY_WORD(x) memory.word[x >> 1] // This is the macro that is going to be used to get the word from the memory 
#define MEMORY_BYTE(x) memory.byte[x] // This is the macro that is going to be used to get the byte from the memory
#define MOVE_OP_BITS(x) (((x) >> 11) & 0x03 ) // this can get the 12th to 10th bit from the value
#define GET_MOVE_VALUE(x) (((x) >> 3)& 0xFF) // this would get us the value thats been stored in the move instruction opcode
#define B15(x)	(((x)>>15) & 0x01)
#define B7(x)	(((x)>>7) & 0x01)
#define GET_RELATIVE_OFFSET(instr) (((instr) >> 7) & 0x7F)  // Extract bits 13 to 7 the offset o\for the LDR and the STR


#define PRPO 9 // This is the bit that is going to be used to get the prepose bit
#define DEC 8 // This is the bit that is going to be used to get the decrement bit
#define INC 7 // This is the bit that is going to be used to get the increment bit
#define REGISTER 0 // This is the value that is going to be used to get the register value
#define PC Register_file.WORD[0][7] // This is the program counter that is going to be used to store the address of the next instruction
#define SP Register_file.WORD[0][6] // This is the stack pointer that is going to be used to store the address of the top of the stack
#define LR Register_file.WORD[0][5] // This is the link register that is going to be used to store the return address of the function


// psw BITS 
#define CARRY psw.bits.C // the PSW carry bit
#define ZERO psw.bits.Z // the PSW ZERO bit
#define OverFlow psw.bits.V // the PSW overfloe bit
#define NEGATIVE psw.bits.N  // the PSW Negative bit
#define CUR_PRI psw.bits.currentPriority // the PSW current priority bit
#define PREV_PRI psw.bits.previousPriority // the PSW old priority bit
#define Highest_Priority 7 // This is the highest priority that can be 
#define PSW_RAW psw.raw // the raw val of PSW
#define PSW_SLEEP psw.bits.SLP
#define PSW_FLAG_MASK 0x01F // This is the mask that is going to be used to get the flags for the SETCC adn CLRCC instructions
#define PSW_FAULT psw.bits.FLT // this is the fault bit in the PSW



#define WORD_SIZE 2 // For eh step size of the Ld function
#define Byte_Size 1 // For eh step size of the Ld function

#define HIGH_BYTE_CLEAR 0x00  // Used in MOVLZ (High byte set to 0x00)
#define HIGH_BYTE_SET   0xFF  // Used in MOVLS (High byte set to 0xFF)


// First decode filters  work on the first 3 bits of the opcode 
#define BL_OPCODE 0x0000 // to decode the BL instructions 
#define BRANCH_OPCODE 0x0001 // to decode the brrank instruction the firssst filter
#define ALU_OPCODE 0x0002 // to decode the  ALU first filter 
#define MOVE_OPCODE 0x0003 // to decode the move instruction the first filter
#define LDR_1 0x0004 // to decode the LDR instruction the first filter
#define LDR_2 0x0005 // to decode the LDR instruction the first filter
#define STR_1 0x0006 // to decode the STR instruction the first filter
#define STR_2 0x0007 // to decode the STR instruction the first filter 

// for the second filter
#define ADD_ADC_SUB_SUBC 0x0000 // to decode the ADD, ADC, SUB, SUBC instructions
#define DADD_GATE 0x0001 // to decode the DADD, AND, XOR, comp instructions
#define OR_BITOPERATION 0x0002  
#define REST_ALU 0x0003 // to decode the rest of the ALU instructions
#define CEX_OPCODE 0x0004 // to decode the CEX instructions
#define Load_OP 0x0006 // to decode the Load instructions
#define Store_OP 0x007 // to decode the Store instructions


// These are the truth table to get the value for the Flags 
extern unsigned carry[2][2][2];
extern unsigned overflow[2][2][2];

// this is the PSW bits with the required padding to make sure it is 16 bits 
typedef struct {
    unsigned C : 1;  // bit 0
    unsigned Z : 1;  // bit 1
    unsigned N : 1;  // bit 2
    unsigned SLP : 1;  // bit 3
    unsigned V : 1;  // bit 4
    unsigned currentPriority : 3;  // bits 5..7
    unsigned FLT : 1;  // bit 8
    unsigned reservedBits9_12 : 4;  // bits 9..12
    unsigned previousPriority : 3;  // bits 13..15
} BITS;


// the union is used to represent the psw so that the raw 16bit value can be read
typedef union {
    BITS bits;
    unsigned short raw;
} PSW;

extern PSW psw; // This is the psw that is going to be used to store the flags

// Enum to know operation so that only the needed flags are update 
typedef enum {
	Addition,
	Not_Addition
} Add_OR_Comp;


// These are the different types of move instructions that
// are going to be IMPLEMENTING 
// using enum we can easily create the switch casses 
enum {	MOVL, MOVLZ, MOVLS, MOVH };

extern void print_register_file(void); // This is the function that is going to be used to print the register file
extern void Load_instruction(void); // This is the function that is going to be used to load the instruction into the memory
extern void Execute_Move(void); // This is the function that is going to be used to execute the move instruction
extern void update_psw(unsigned short src, unsigned short dst, unsigned short res, unsigned short wb, Add_OR_Comp Add_comp); // This is the function that is going to be used to update the flags
extern void print_PSW(void); // Would print the PSW register 

// this would be used to execute the store adn store relative finction 
extern void Store_instruction(void);