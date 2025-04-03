#pragma once

/*
 * File Name: end_instruct.h
 * Created: 23rd March 2025
 * By: Kanav Tyagi
 *
 * This header file defines macros, enums, and function  required for executing
 * the SETCC CLRCC adn the CEX instruction.
 * 
 */


// file for instructions for the last few instruction 
#define CEX_COND(x) ((x) >> 0x0f) // This is t going to be used to get the condition for the CEX instruction
#define SET_CLR_DECIDE_BIT 6 // This is the bit that is going to be used to decide if we need to set or clear the bits
#define GET_BITS_6_4(x) ( ((x) >> 4) & 0x07  ) // getting the deciding bits for the first few  Arthamatic instructions
#define SETPR 0x00 
#define SVC 0x01 

// this enum is used to check the needed condition based on the condition code 
typedef enum {
    CEX_EQ, CEX_NE, CEX_CS, CEX_CC, CEX_MI, CEX_PL, CEX_VS,
    CEX_VC, CEX_HI, CEX_LS, CEX_GE, CEX_LT, CEX_GT, CEX_LE,
    CEX_TR, CEX_FL
}CEX_Cond;


//////////////////////////////////

#define Curent_Exec_State cex_state.bits.execState
#define True_Count cex_state.bits.trueCount
#define False_Count cex_state.bits.falseCount
typedef union {
    struct {
        unsigned short execState : 3;     // Execution state (NORMAL, etc.)
        unsigned short trueCount : 5;     // Count of true
        unsigned short falseCount : 5;    // Count of false
        unsigned short reserved : 3;      // Padding or future use
    } bits;
    unsigned short raw;
} CEX_State;

extern CEX_State cex_state;
/////////////////////////
// this is the enum that is going to be used to chech the state
typedef enum {
    NORMAL, // execute regardless
    EXEC_TRUTH, // execute till true count is not 0
    SKIP_TRUTH, // skip till true count is not 0
    EXEC_FALSE, // execute till false count is not 0
    SKIP_FALSE // skip till false count is not 0
} ExecState;



//// global to keep track of the current state
//extern ExecState Curent_Exec_State;
//
//// global to keep track of the True count 
//extern unsigned char True_Count;
//
//// global to keep track of the false count 
//extern unsigned char False_Count;

extern void Set_PSW(void); // the function to execyte SETCC

extern void handle_update_psw(void); // checks opcode to call the either set PSW or clear PSW
extern void clear_PSW(void); // the function to execute CLRCC
extern void cex(void); // handle the CEX instruction
extern bool check_cex_cond(unsigned char Code); // checks he condtion for the given condition code and returns the result
extern bool check_condi(void); // checks the current condition and changes the state if needed and lets the cpu know weather we need
                               // to execute the instruction or not    

extern void Set_Priority(void); 
extern void Super_Call(void);