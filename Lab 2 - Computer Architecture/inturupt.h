#pragma once
#define IVT_BASE 0xFFC0
#define ILLEGAL_ADDR 9
#define ILLEGAL_INSTR 8
#define PUSH_CPU_STATE()         \
    do {                         \
        SP -= 2; MEMORY_WORD(SP) = PC;           \
        SP -= 2; MEMORY_WORD(SP) = LR;           \
        SP -= 2; MEMORY_WORD(SP) = psw.raw;      \
        SP -= 2; MEMORY_WORD(SP) = cex_state.raw;\
    } while (0)



#define PULL_CPU_STATE()          \
    do {                         \
        cex_state.raw = MEMORY_WORD(SP); SP += 2; \
        psw.raw = MEMORY_WORD(SP); SP += 2;       \
        LR = MEMORY_WORD(SP); SP += 2;            \
        PC = MEMORY_WORD(SP); SP += 2;            \
    } while (0)


// print out the inturupt table
extern void print_interrupt_table(void);
extern void trigger_interrupt(unsigned char vector_num);


