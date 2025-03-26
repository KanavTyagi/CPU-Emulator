#pragma once
//////////////////////////// No changes from A 1 yet ///////////////////////////////////

#include <signal.h> 
#include <time.h>



// the following are the macros thaat are going to be used
// to decrypt the user input and be able to traverse the switch case and call the 
// the needed fuinction
#define EXIT '0'
#define RUN '1'
#define MENUE 'M'
#define menue 'm'
#define BREAKPOINT 'B'
#define BreakPoint 'b'
#define Run_Coustom '2'
#define Show_mem '3'
#define UPDATING_PC '4'
#define Show_Reg_File '5'
#define Show_PSW '6'
#define UPD_REGISTER 'r'
#define upd_register 'R'
#define LOAD_NEW 'L'
#define load_new 'l'







extern volatile sig_atomic_t ctrl_c_fnd;
extern unsigned short breakpoint;

extern void sigint_hdlr(void); 
extern void my_sleep_ms(unsigned int seconds);
extern void print_menue();
extern void setup_breakpoint(void);
extern void update_register(void);
extern void Run_CPU(void);