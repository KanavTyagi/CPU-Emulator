#pragma once
/*
 * File Name: inurupt.h
 * Created: 23rd March 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This header file defines macros and function declarations related to exception
 * and interrupt handling. It includes macros for pushing/pulling CPU state,
 * constants for interrupt vector locations, and exception vector numbers.
 */

#define IVT_BASE 0xFFC0   // Base address of the Interrupt Vector Table (IVT)
#define VECTOR_SIZE 4        // Each interrupt vector occupies 4 bytes (PC + PSW)

 // Exception vector numbers
#define ILLEGAL_INSTR   8        // Illegal instruction fault vector
#define ILLEGAL_ADDR    9        // Illegal address access fault vector
#define Prio_Fault      10       // Priority fault  vector
#define Double_Fault    11       // Double fault vector

#define LAST_MEM_ADDRESS 0xFFFF  // Last valid memory address (used to detect end of ISR)
#define VECTOR_SIZE         4                    // Size of each interrupt vector
#define VECTR_PC_ADDRESS_OFFSET 2                // Offset for PC in interrupt vector
#define VECTTOR_TABLE_SIZE 16 // Size of the interrupt vector table (16 vectors)
// Checks if a memory address is even 
#define ADDRS_CHECK(x) (((x) & 0x0001) == 0x0000)
#define RETURN_ADDRESS 0xFFFF

// Macro to push CPU state onto the stack (SP)
// Saves: PC, LR, PSW, and conditional execution state (cex_state)
#define PUSH_CPU_STATE               \
    do {                               \
        SP -= 2; bus(SP, &PC, WRITING, WORD, FALSE);           \
        SP -= 2; bus(SP, &LR, WRITING, WORD, FALSE);   \
        SP -= 2; bus(SP, &PSW_RAW, WRITING, WORD, FALSE);      \
        SP -= 2; bus(SP, &cex_state.raw, WRITING, WORD, FALSE);\
    } while (0)


// Macro to pull CPU state from the stack (SP)
// Restores: cex_state, PSW, LR, and PC (reverse of push)
#define PULL_CPU_STATE()               \
    do {                               \
        bus(SP, &cex_state.raw, READING, WORD, FALSE); SP += 2; \
        bus(SP, &PSW_RAW, READING, WORD, FALSE);      SP += 2; \
        bus(SP, &LR, READING, WORD, FALSE);           SP += 2; \
        bus(SP, &PC, READING, WORD, FALSE);           SP += 2; \
    } while (0)


// to keep track of the intrupts encountered to pull the right number of times.

extern int Intrupt_Count;
// Displays the interrupt vector table
extern void print_interrupt_table(void);

// Triggers an interrupt using the specified vector number
// Pushes CPU state and redirects PC to the handler
extern void trigger_interrupt(unsigned char vector_num);

