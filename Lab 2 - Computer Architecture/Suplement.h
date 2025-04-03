#pragma once
//////////////////////////// No changes from A 1 yet ///////////////////////////////////


/*
 * File Name: Suplement.h
 * Created: 29th January 2025
 * By: Kanav Tyagi
 *
 * This header file defines macros and function  required for user intractions
 */
#include <signal.h> 
#include <time.h>



// the following are the macros thaat are going to be used
// to decrypt the user input and be able to traverse the switch case and call the 
// the needed fuinction

// these are the macros that wwill help us process the user input and call the needed function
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
#define VIEW_CACHE 'C'
#define view_cache 'c'
#define UPDATE_CACHE 'U'
#define update_cache 'u'
#define DISPLAY_DEVICE 'd'
#define IVR 'v'

// for the ctrol c signal handler
extern volatile sig_atomic_t ctrl_c_fnd;

// the global to keep track of the breakpoint 
extern unsigned short breakpoint;

extern void sigint_hdlr(void); // to facilitate thee ctrl c software
extern void my_sleep_ms(unsigned int seconds); // delay used for  debiging to see the output of each instruction
extern void print_menue(); // this function is going to be used to print the menue
extern void setup_breakpoint(void); // this function is going to be used to set up the breakpoint
extern void update_register(void); // this function is going to be used to update the register
extern void Run_CPU(void); //	this function is going to be used to run the CPU