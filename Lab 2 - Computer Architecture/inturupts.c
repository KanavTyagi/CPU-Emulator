
#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "Suplement.h"
#include "end_instruction.h"
#include "Cache.h"
#include "exception.h"
#include "inturupt.h"

// #define DEBUG

void trigger_interrupt(unsigned char vector_num) {


    if (vector_num != Double_Fault && (PSW_FAULT == 1)) {
        //printf("\n\n Double Faulting\n");
		trigger_interrupt(Double_Fault);
        return;
    }
    // save the cpu state
    PUSH_CPU_STATE();
    // Save previous priority
    unsigned char prev_priority = CUR_PRI;

    // Load new PSW from vector table
    unsigned short psw_addr = IVT_BASE + vector_num * 4;
    unsigned short pc_addr = psw_addr + 2;

    // load teh new PSW
    bus(psw_addr, &PSW_RAW, READING, WORD);
    PSW_SLEEP = 0; // Force wake

    PREV_PRI = prev_priority;

    // Load PC from vector
	bus(pc_addr, &PC, READING, WORD);
	//printf("PC : %04X\n", PC);
    //PC = MEMORY_WORD(pc_addr);

    // Set LR to FFFF to detect ISR return
    LR = 0xFFFF;

    // Clear CEX state
    cex_state.raw = 0;

    // chek and see if need to set the fault bit
    if (vector_num >= ILLEGAL_INSTR && vector_num <= Double_Fault) {
        PSW_FAULT = 1;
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

    for (int i = 0; i < 16; i++) {
        unsigned short psw_address = 0xFFC0 + i * 4;
        unsigned short pc_address = psw_address + 2;

        unsigned short psw = MEMORY_WORD(psw_address);
        unsigned short pc = MEMORY_WORD(pc_address);

        unsigned char priority = (psw >> 5) & 0x7; // Current priority (bits 7..5)

        printf("|   %2d   |   0x%04X   |       %2d       |\n", i, pc, priority);
    }

}
