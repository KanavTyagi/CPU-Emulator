#pragma once

#include <stdio.h>
#include <time.h>
#include <conio.h>  // For kbhit() and getch()
#include "Loader.h"
#define GET_BITS_6_4(x) ( ((x) >> 4) & 0x07  ) // getting the deciding bits for the first few  Arthamatic instructions
#define DEVICE_BASE 0x0000
#define DEFAULT_INTERVAL 1
#define MS_IN_SEC 1000
#define SCREEN_DELAY 100
// Device Control and Status Register Bit Fields
typedef struct{
    unsigned IE : 1;  // Interrupt Enable
    unsigned IO : 1;  // I/O in progress
    unsigned DBA : 1;  // Data Buffer Available
    unsigned OF : 1;  // Overflow
    unsigned ENA : 1;  // Enable device
    unsigned res : 3; // Reserved bits
} CSR;  // Control and Status Register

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
extern void load_device(void);


// TIMER

#define CLK_INTRP 0
// Timer memory-mapped addresses
#define CLKCSR 0x0000
#define CLKDR  0x0001

// Screen memory-mapped addresses
#define SCR_INTRP 2
#define SCRCSR 0x0004
#define SCRDR  0x0005

// Keyboard memory-mapped addresses
#define KB_INTRP 1
#define KBCSR 0x0002
#define KBDR  0x0003

// DBA bit is bit 2
#define DBA_BIT (1 << 2)



#define IE_BIT   (1 << 0)
#define IO_BIT   (1 << 1)
#define DBA_BIT  (1 << 2)
#define OF_BIT   (1 << 3)
#define ENA_BIT  (1 << 4)

// Seting up the system 
extern void init_devices_and_psw(void);



// clock
extern clock_t timer_next_tick;
extern bool timer_started;

extern unsigned char screen_output_buffer;
extern clock_t screen_ready_time;
extern bool screen_busy;

extern clock_t kb_ready_time;
extern bool kb_ready;


// Devices 
extern void print_device_ports(void);
extern void check_timer();
extern void check_screen();
extern void write_to_screen(unsigned char ch);
extern void check_keyboard();
// extern void clear_keyboard_dba_on_read();
extern void check_and_trigger_top_interrupt();
extern void Pending_check();
extern void check_dev_states(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B);
 


