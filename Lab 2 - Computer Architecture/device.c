
/*
 * File Name: device.c
 * Created: 23rd March 2025
 * By: Kanav Tyagi
 *
 * Description:
 * This file contains functions responsible for simulating the behavior of memory-mapped devices
 * It handles device register access, screen output, keyboard input,
 * timer ticks, DBA/OF flags, and interrupt priority resolution.
 *
 * print_device_ports(): Prints the Control and Status Registers (CSR) and Data Registers (DR) of all devices.
 * check_timer(): emulates timer ticking, sets DBA and OF flags as needed
 * check_screen(): Handles screen output after a simulated delay and sets DBA.
 * write_to_screen(): Receives characters written to SCRDR and sets up timing for output.
 * check_keyboard(): Polls for key presses, stores input in KBDR, and sets DBA/OF flags.
 * check_dev_states(): Detects reads/writes to device addresses and updates CSR/DR accordingly.
 * Prog_Intru_Contr(): Scans all devices and triggers the highest-priority interrupt (if above CUR_PRI).
 * Tail_chain(): evaluates pending interrupts against PREV_PRI to handle nested interrupts when returning from an isr
 */

 /*
  * File Name: device.c
  * Created: 23rd March 2025
  * By: Kanav Tyagi
  *
  * Description:
  * This file contains functions responsible for simulating the behavior of memory-mapped devices
  * It handles device register access, screen output, keyboard input,
  * timer ticks, DBA/OF flags, and interrupt priority resolution.
  *
  * print_device_ports(): Prints the Control and Status Registers (CSR) and Data Registers (DR) of all devices.
  * check_timer(): emulates timer ticking, sets DBA and OF flags as needed
  * check_screen(): Handles screen output after a simulated delay and sets DBA.
  * write_to_screen(): Receives characters written to SCRDR and sets up timing for output.
  * check_keyboard(): Polls for key presses, stores input in KBDR, and sets DBA/OF flags.
  * check_dev_states(): Detects reads/writes to device addresses and updates CSR/DR accordingly.
  * Prog_Intru_Contr(): Scans all devices and triggers the highest-priority interrupt (if above CUR_PRI).
  * Tail_chain(): evaluates pending interrupts against PREV_PRI to handle nested interrupts when returning from an isr
  */

#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"
#include "end_instruction.h"
#include "device.h"
#include "inturupt.h"

Device devices[NUM_DEVICES] = { Initilizer };  // Zero-initialized
bool device_pending[NUM_DEVICES] = { Initilizer };  // Zero-initialized
//#define DEBUGCLK
//#define DEBUGSCR
//#define DEBUGCHK

clock_t kb_ready_time = Initilizer;
bool kb_ready = false;

void print_device_ports(void) {
    printf("====================================================================\n");
    printf("| Dev  | Addr   | CSR  |  IE | IO |  DBA | OF | ENA  | DR   | DR Addr |\n");
    printf("====================================================================\n");

    for (int dev = 0; dev < NUM_DEVICES; dev++) {
        unsigned short csr_addr = DEVICE_BASE + (dev * 2);
        unsigned short dr_addr = DEVICE_BASE + (dev * 2) + 1;

        CSR_u csr = { 0 };
        csr.raw = MEMORY_BYTE(csr_addr);
        unsigned char dr = MEMORY_BYTE(dr_addr);

        printf("|  %2d  | 0x%04X | 0x%02X |  %2d | %2d |  %2d  | %2d |  %2d  | 0x%02X |  0x%04X |\n",
            dev, csr_addr, csr.raw,
            csr.bits.IE, csr.bits.IO, csr.bits.DBA, csr.bits.OF, csr.bits.ENA,
            dr, dr_addr);
    }
    printf("====================================================================\n");
}

// Global timer variables
clock_t timer_next_tick = Initilizer;
bool timer_started = false;

// This function is used to check the timer and handle its behavior
// It checks if the timer has expired, sets the DBA and OF flags,
// and triggers an interrupt if IE is enabled
void check_timer() {

    // Variable to hold the Control and Status Register (CSR) value
    unsigned short csr = Initilizer;
    csr = MEMORY_BYTE(CLKCSR);  // Read the CLKCSR value from memory
    //bus(CLKCSR, &csr, READING, BYTE);  // Read the CLKCSR value from memory

    // Variable to hold the Data Register (DR) value (used for interval)
    unsigned short dr = Initilizer;
    bus(CLKDR, &dr, READING, BYTE, FALSE);  // Read the CLKDR value from memory

    // If the timer is disabled , skip 
//    if (!(csr & ENA_BIT)) {
//#ifdef DEBUGCLK
//        printf("Timer disabled. Skipping check.\n");
//#endif
//        return;
//    }

    // If the timer has not been started we initialize it
    if (!timer_started) {
        unsigned char interval = dr; // Get the interval from data register
        if (interval == Initilizer) interval = DEFAULT_INTERVAL;  // Default to interval of 1 if DR is 0

        // Convert interval to milliseconds and set the next tick time
        unsigned int interval_ms = MS_IN_SEC / interval;
        // the clock() function returns the number of clock ticks since the program started
        // The CLOCKS_PER_SEC constant is used to convert clock ticks to seconds
        timer_next_tick = clock() + (interval_ms * CLOCKS_PER_SEC) / MS_IN_SEC;
        timer_started = true;  // Set flag to indicate timer has been started

#ifdef DEBUGCLK
        printf("First tick initialized. Interval = %d ms | Next tick = %ld\n", interval_ms, timer_next_tick);
#endif
        return;
    }

    // Timer has already been started — check if it's time to trigger the tick
    clock_t current_time = clock();
    if (current_time >= timer_next_tick) {

        // If DBA was already set and another tick occurred, overflow happened
        if (csr & DBA_BIT) {
            csr |= OF_BIT;  // Set the overflow flag
            bus(CLKCSR, &csr, WRITING, BYTE, FALSE);  // Write updated CSR to memory

#ifdef DEBUGCLK
            printf("TIMER Overflow occurred. OF bit set.\n");
#endif
        }

        // Set the DBA bit to indicate timer expired
        csr |= DBA_BIT;
        bus(CLKCSR, &csr, WRITING, BYTE, FALSE);  // Write updated CSR to memory

        // Schedule the next timer tick based on the current interval
        unsigned char interval = dr;
        if (interval == FALSE) interval = DEFAULT_INTERVAL;
        unsigned int interval_ms = MS_IN_SEC / interval;
        timer_next_tick = current_time + (interval_ms * CLOCKS_PER_SEC) / MS_IN_SEC;

#ifdef DEBUGCLK
        printf("Timer expired. DBA bit set. Current: %ld | Next tick: %ld\n", current_time, timer_next_tick);
#endif

        // If interrupts are enabled, then we trigger the clock interrupt
        if (csr & IE_BIT) {
            //trigger_interrupt(CLK_INTRP);

#ifdef DEBUGCLK
            printf("Timer Interrupt triggered \n");
#endif
        }
    }

    // If timer hasn't expired yet, clear the DBA bit just in case
    else {
        //csr &= ~DBA_BIT;  // Clear the DBA bit
        bus(CLKCSR, &csr, WRITING, BYTE, FALSE);  // Write updated CSR to memory
    }
}




unsigned char screen_output_buffer = Initilizer;
clock_t screen_ready_time = Initilizer;
bool screen_busy = false;

// This function checks if the screen is ready to display the character
// It only outputs the character after a delay
void check_screen() {

    unsigned short csr = Initilizer;  // Temporary variable to hold SCRCSR value

    // Read the Screen Control and Status Register (SCRCSR)
    bus(SCRCSR, &csr, READING, BYTE, FALSE);

    // If screen is not enabled, we skip the rest
    if (!(csr & ENA_BIT)) return;

    // If screen is busy AND enough time has passed
    if (screen_busy && clock() >= screen_ready_time) {

        // Output the saved character to the screen
        putchar(screen_output_buffer);
        fflush(stdout);  // Flush to ensure it prints right away

        screen_busy = false;   // Mark screen as no longer busy

        csr |= DBA_BIT;        // Set DBA to show screen is ready for next character
        bus(SCRCSR, &csr, WRITING, BYTE, FALSE);  // Write back to SCRCSR

#ifdef DEBUGSCR
        printf("Char '%c' flushed. DBA set.\n", screen_output_buffer);
#endif

        // If interrupt is enabled, trigger screen interrupt
        if (csr & IE_BIT) {
            //trigger_interrupt(SCR_INTRP);
#ifdef DEBUGSCR
            printf("Interrupt triggered\n");
#endif
        }
    }
}

// this is called when the data register is written into 

void write_to_screen(unsigned char ch) {
    unsigned short csr = Initilizer;

    // Read the SCRCSR to check screen state
    bus(SCRCSR, &csr, READING, BYTE, FALSE);

    // If screen is disabled ignoreing the write
    if (!(csr & ENA_BIT)) {
#ifdef DEBUGSCR
        printf("SCREEN not enabled. Ignoring write.\n");
#endif
        return;
    }

    // Save the character to a buffer and mark screen as busy
    screen_output_buffer = ch;
    screen_busy = true;

    // Clear DBA bit because we're  processing the character
    csr &= ~DBA_BIT;
    bus(SCRCSR, &csr, WRITING, BYTE, FALSE);  // Update the CSR to clear DBA

    // Set when the screen will be ready (~10ms later)
    screen_ready_time = clock() + (SCREEN_DELAY * CLOCKS_PER_SEC) / MS_IN_SEC;

#ifdef DEBUGSCR
    printf("Char '%c' written. Screen busy \n", ch);
#endif
}


// Assume the ena is set

// This function checks if a key has been pressed on the keyboard
// If a key is pressed, it stores the character, sets the DBA bit,
// and triggers an interrupt if enabled
void check_keyboard() {

    // Check if a key was pressed using standard C function (_kbhit())
    if (_kbhit()) {

        // Get the character using _getch()
        char ch = _getch();

        // Create a variable to store the control/status register value
        unsigned short upd_reg = 0;

        // Read the current value of the Keyboard Control and Status Register (KBCSR)
        bus(KBCSR, &upd_reg, READING, WORD, FALSE);

        if (upd_reg & DBA_BIT) {
            // The older data will be overwroitten 
            upd_reg |= OF_BIT;  // Set overflow if DBA was already set
        }

        // Set the DBA (Data Buffer Available) bit — means a new character is ready
        upd_reg |= DBA_BIT;

        // Write the updated KBCSR value back to memory (lower byte only)
        bus(KBCSR, &upd_reg, WRITING, BYTE, FALSE);

        // Write the character into the Keyboard Data Register (KBDR)
        // We cast the char pointer to short to match the bus() signature
        bus(KBDR, (unsigned short*)&ch, WRITING, BYTE, FALSE);

        // Check if the IE (Interrupt Enable) bit is set in the CSR
        // If yes, then trigger a keyboard interrupt
        if (upd_reg & IE_BIT) {
            //trigger_interrupt(KB_INTRP);  // Call the function to handle the keyboard interrupt
        }
    }
}

void check_dev_states(unsigned short mar, unsigned short* mbr, Read_Or_Write R_OR_W, Word_Or_Byte W_O_B) {
    if (mar == SCRDR && R_OR_W == WRITING) {
        unsigned char data = (unsigned char)(*mbr & 0x00FF);  // Extract lower byte
        write_to_screen(data);  // Pass character to output buffer
#ifdef DEBUGCHK
        printf("Screen Writing to SCRDR: '%c' (0x%02X)\n", data, data);
#endif
    }
    if (R_OR_W == READING && mar == CLKCSR) {
        // Clear DBA upon read of Timer CSR
        MEMORY_BYTE(CLKCSR) &= ~DBA_BIT;

#ifdef DEBUGCHK
        printf("Timer CSR read — DBA bit cleared.\n");
#endif
    }
    if (R_OR_W == READING && mar == KBDR) {
        // Clear DBA upon read of CSR
        MEMORY_BYTE(KBCSR) &= ~DBA_BIT;

#ifdef DEBUGCHK
        printf("Keyboard CSR read — DBA bit cleared.\n");
#endif
    }
}




// this calls the needed intrupt service routine for the device
// based on the priority 
void Prog_Intru_Contr() {

    // vatiable to keep track of the highest priority device
    int top_vector = invalid;
    // the highest priority device's priority
    int top_priority = invalid;


    // Loop reads all the devices and checks if they have intrupted
    for (int vector = Initilizer; vector < NUM_DEVICES; vector++) {

        // psw_addr is the address of the device's PSW in the IVT
        unsigned short psw_addr = IVT_BASE + vector * VECTOR_SIZE;
        // pc_addr is the address of the device's PC in the IVT
        unsigned short pc_addr = psw_addr + VECTR_PC_ADDRESS_OFFSET;

        // Read device priority
        unsigned short psw_val;
        bus(psw_addr, &psw_val, READING, WORD, FALSE);


        PSW dev_psw = { Initilizer };
        dev_psw.raw = psw_val;
        unsigned char dev_priority = dev_psw.bits.currentPriority;

        // Device status lives in memory-mapped CSR
        // Convert vector to device CSR addr
        unsigned short csr_addr = CSR_ADRESS(vector);
        unsigned short csr_val = { Initilizer };
        // Checo
        //csr_val = MEMORY_BYTE(csr_addr);  // Read CSR value from memory
        bus(csr_addr, &csr_val, READING, BYTE, FALSE);

        // if intrupt enabled adn the device priority gretater than current priority
        if ((csr_val & DBA_BIT) && (csr_val & IE_BIT) && dev_priority > CUR_PRI) {
            // if it has higher priority then the rest of the device chejed
            if (dev_priority > top_priority) {
                // make it the one that would be serviced
                top_priority = dev_priority;
                top_vector = vector;
            }
            else {
                // Priority is too low — mark as pending
                device_pending[vector] = true;
            }
        }
    }

    // if the some device has intrupted then service the one with the hghest 
    // priority
    if (top_vector != invalid) {

        // call the ISR for the device with the hoghest priority
        trigger_interrupt(top_vector);
    }
}



// this function helps with tailchaingin
// after retutning from an ISR it checks if thier are pending intrupt 
void Tail_chain() {
    // run a loop from device 0 to 7
    for (int vector = Initilizer; vector < NUM_DEVICES; vector++) {

        // if the device has been marked as device pendind then 
        if (device_pending[vector]) {
            // Get priority from IVT
            unsigned short psw_val;
            unsigned short psw_addr = IVT_BASE + vector * Initilizer;
            bus(psw_addr, &psw_val, READING, WORD, FALSE);
            PSW psw_temp = { Initilizer };
            psw_temp.raw = psw_val;
            // if the device priority is greater than the current priority then 
            // we need to service it 
            if (psw_temp.bits.currentPriority > PREV_PRI) {
                device_pending[vector] = false;  // Clear flag
				Intrupt_Count++;  // Increment interrupt count
                trigger_interrupt(vector);
            }
        }
    }

}








