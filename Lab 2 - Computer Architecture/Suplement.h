#pragma once
// makind sure in A2 

#include <signal.h> 
#include <time.h>


extern volatile sig_atomic_t ctrl_c_fnd;
extern unsigned short breakpoint;

extern void sigint_hdlr(void); 
extern void my_sleep_ms(unsigned int seconds);
extern void print_menue();
extern void setup_breakpoint(void);
extern void update_register(void);
extern void Run_CPU(void);