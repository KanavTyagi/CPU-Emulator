#pragma once


/*
 * File Name: device.h
 * Created: 23rd March 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This header file defines constants, macros, structures, and function prototypes
 * for handling memory-mapped I/O devices such as the Timer, Keyboard, and Screen.
 * It includes CSR bit masks, device register addresses, and device state management functions.
 */

#include <stdio.h>
#include <time.h>
#include <conio.h>  // For kbhit() and getch()
#include "Loader.h"


#define GET_BITS_6_4(x)     (((x) >> 4) & 0x07)   // Gets bits 6 to 4 from instruction
#define DEVICE_BASE         0x0000               // Base address for device registers
#define DEFAULT_INTERVAL    1                    // Default interval value if DR is 0
#define MS_IN_SEC           1000                 // Number of ms in a second
#define SCREEN_DELAY        100                  // Screen write delay in ms
#define invalid             -1                   // Used for invalid status
#define VECTOR_SIZE         4                    // Size of each interrupt vector
#define VECTR_PC_ADDRESS_OFFSET 2                // Offset for PC in interrupt vector
#define CSR_ADRESS(x) (DEVICE_BASE + (x * 2)) // CSR address calculation
#define DR_ADRESS(x) (DEVICE_BASE + (x * 2) + 1) // DR address calculation

 // Device Control and Status Register bitfields
typedef struct{
    unsigned IE : 1;  // Interrupt Enable
    unsigned IO : 1;  // I/O in progress
    unsigned DBA : 1;  // Data Buffer Available
    unsigned OF : 1;  // Overflow
    unsigned ENA : 1;  // Enable device
    unsigned res : 3; // Reserved bits
} CSR;  // Control and Status Register




// Union to allow accessing CSR as a byte or as individual bits
typedef union {
    CSR bits;
    unsigned char raw;
} CSR_u;


// Full Device: CSR + Data Register
typedef struct {
    CSR csr;
    unsigned char data;
} Device;

// Number of devices supported
#define NUM_DEVICES 8

// Device identifiers
#define TIMER_ID    0
#define KEYBOARD_ID 1
#define SCREEN_ID   2

// Global device array
extern Device devices[NUM_DEVICES]; 
extern bool device_pending[8];


// TIMER intrupt vector 

#define CLK_INTRP 0
// Timer memory-mapped addresses
#define CLKCSR 0x0000
#define CLKDR  0x0001

// Screen memory-mapped addresses adn intrupt vector 
#define SCR_INTRP 2
#define SCRCSR 0x0004
#define SCRDR  0x0005

// Keyboard memory-mapped addresses adn intrupt vector 
#define KB_INTRP 1
#define KBCSR 0x0002
#define KBDR  0x0003

// BIT MASKS FOR CSR FLAGS
#define DBA_BIT (1 << 2)
#define IE_BIT   (1 << 0)
#define IO_BIT   (1 << 1)
#define DBA_BIT  (1 << 2)
#define OF_BIT   (1 << 3)
#define ENA_BIT  (1 << 4)



// GLOBAL DEVICE STATE VARIABLES

// Timer
extern clock_t timer_next_tick;   // Time for the next timer tick
extern bool timer_started;        // Flag to check if timer is running

// Screen
extern unsigned char screen_output_buffer; // Holds char to display
extern clock_t screen_ready_time;          // Time when screen becomes ready
extern bool screen_busy;                   // Flag for screen busy state

// Keyboard
extern clock_t kb_ready_time;     // Time when keyboard is ready
extern bool kb_ready;             // Flag for keyboard readiness


extern void init_devices_and_psw(void); // Initializes devices CSR adn PSW 

// Utility functions for devices
extern void print_device_ports(void);// Prints the CSR + DR table for all devices
extern void check_timer();  // Timer tick checking and handling
extern void check_screen(); // Handles screen polling
extern void write_to_screen(unsigned char ch); // Writes a character to the screen (with artifical delay)
extern void check_keyboard(); // Detects key press and updates KBDR

// Interrupt handling functions
extern void Prog_Intru_Contr();  // Handles interrupt 
extern void Tail_chain();     // Scans for any pending device interrupts to enable tailchaing 

// Device read/write state checking based on address
extern void check_dev_states(unsigned short mar, unsigned short* mbr,
    Read_Or_Write R_OR_W, Word_Or_Byte W_O_B); // Verifies if MAR targets device and updates CSR/DR accordingly

