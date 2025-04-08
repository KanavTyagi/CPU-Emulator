/*
 * File Name: intrupts.c.c
 * Created: 3rd April 2025
 * By: Kanav Tyagi
 *
 * Contains functions responsible for Exception and Interrupt handling
 *
 *
 * trigger_interrupt: This function is called to trigger an interrupt using the specified vector number.
 * print_interrupt_table: used to print the interrupt vector table with the coorsedponding Pc adn priority
 */
#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "Suplement.h"
#include "end_instruction.h"
#include "Cache.h"
#include "device.h"
#include "inturupt.h"


int Intrupt_Count = Initilizer;
// #define DEBUG


// this is the function that is going to enter the ISR
void trigger_interrupt(unsigned char vector_num) {

    // increment the inrupt count
    Intrupt_Count++;
    // if not already in the double fault state and the fault bit is set
    // we would trigger the bounnle fault
    if (vector_num != Double_Fault && (PSW_FAULT == TRUE)) {
        //printf("\n\n Double Faulting\n");
		trigger_interrupt(Double_Fault);
        return;
    }
    // save the cpu state
    PUSH_CPU_STATE;
    // Save previous priority
    unsigned char prev_priority = CUR_PRI;

    // Load new PSW from vector table
    unsigned short psw_addr = IVT_BASE + vector_num * VECTOR_SIZE;
    unsigned short pc_addr = psw_addr + VECTR_PC_ADDRESS_OFFSET;

    // load teh new PSW
    bus(psw_addr, &PSW_RAW, READING, WORD, FALSE);
    PSW_SLEEP = FALSE; // Force wake

    PREV_PRI = prev_priority;

    // Load PC from vector
	bus(pc_addr, &PC, READING, WORD, FALSE);
	//printf("PC : %04X\n", PC);
    //PC = MEMORY_WORD(pc_addr);

    // Set LR to FFFF to detect ISR return
    LR = LAST_MEM_ADDRESS;

    // Clear CEX state
    cex_state.raw = FALSE;

    // chek and see if need to set the fault bit
    if (vector_num >= ILLEGAL_INSTR && vector_num <= Double_Fault) {
        PSW_FAULT = TRUE;
    }

#ifdef DEBUG
    printf("=== INTERRUPT TRIGGERED ===\n");
    printf("Vector: %d\n", vector_num);
    printf("New PC: %04X | New PSW Priority: %d\n", PC, psw.bits.currentPriority);
    printf("Stack pushed: PC, LR, PSW, CEX\n");
#endif

}


void print_interrupt_table(void) {
    printf("===========================================\n");
    printf("| Vector | Entry Point | Priority Level |\n");
    printf("===========================================\n");

    for (int i = Initilizer; i < VECTTOR_TABLE_SIZE; i++) {
        unsigned short psw_address = IVT_BASE + i * VECTOR_SIZE;
        unsigned short pc_address = psw_address + VECTR_PC_ADDRESS_OFFSET;

		PSW psw = { Initilizer }; // read the PSW from the memory
		bus(psw_address, &psw.raw, READING, WORD, FALSE);
        //psw.raw = MEMORY_WORD(psw_address);
		
        unsigned short pc = Initilizer;
        bus(pc_address, &pc, READING, WORD, FALSE);
        unsigned char priority = psw.bits.currentPriority; // Current priority (bits 7..5)

        printf("|   %2d   |   0x%04X   |       %2d       |\n", i, pc, priority);
    }

}
