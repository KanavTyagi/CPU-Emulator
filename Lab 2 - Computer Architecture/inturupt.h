#pragma once
#define IVT_BASE 0xFFC0
#define ILLEGAL_ADDR 9
#define ILLEGAL_INSTR 8
#define Double_Fault 11
#define Prio_Fault 10
#define PUSH_CPU_STATE()         \
    do {                         \
        SP -= 2; bus(SP,&PC,WRITING,WORD);\
        SP -= 2; bus(SP,&LR,WRITING,WORD);        \
        SP -= 2; bus(SP,&PSW_RAW,WRITING, WORD); \
        SP -= 2; bus(SP,&cex_state.raw,WRITING, WORD);\
    } while (0)



#define PULL_CPU_STATE()          \
    do {                         \
        bus(SP,&cex_state.raw,READING, WORD);; SP += 2; \
        bus(SP,&PSW_RAW,READING, WORD); SP += 2;       \
        bus(SP,&LR,READING,WORD);; SP += 2;            \
        bus(SP,&PC,READING,WORD); SP += 2;            \
    } while (0)


// print out the inturupt table
extern void print_interrupt_table(void);
extern void trigger_interrupt(unsigned char vector_num);


