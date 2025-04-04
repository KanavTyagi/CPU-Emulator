#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"
#include "end_instruction.h"
#include "exception.h"
#include "inturupt.h"

Device devices[NUM_DEVICES] = { 0 };  // Zero-initialized

//#define DEBUGCLK
//#define DEBUGSCR

clock_t kb_ready_time = 0;
bool kb_ready = false;

void print_device_ports(void) {
    printf("====================================================================\n");
    printf("| Dev  | Addr   | CSR  |  IE | IO |  DBA | OF | ENA  | DR   | DR Addr |\n");
    printf("====================================================================\n");

    for (int dev = 0; dev < NUM_DEVICES; dev++) {
        unsigned short csr_addr = DEVICE_BASE + (dev * 2);
        unsigned short dr_addr = DEVICE_BASE + (dev * 2) + 1;

        CSR_u csr = {0};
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
clock_t timer_next_tick = 0;
bool timer_started = false;

// This function checks the timer and updates the 
// DBA and OF bits if needed
void check_timer() {
    //unsigned char* csr = &MEMORY_BYTE(CLKCSR);

    // read the csr 
	unsigned short csr = 0;
    bus(CLKCSR, &csr, READING, BYTE);  // Read CSR register

    //unsigned char* dr = &MEMORY_BYTE(CLKDR);
    unsigned short dr = 0;
    bus(CLKDR, &dr, READING, BYTE);



    // Timer disabled
    if (!(csr & ENA_BIT)) {
#ifdef DEBUGCLK
        printf("[TIMER] Timer disabled. Skipping check.\n");
#endif
        return;
    }

    // Timer not yet started — initialize
    if (!timer_started) {
        unsigned char interval = dr;
        if (interval == 0) interval = 1;  // Default to 1 (1000ms)

        unsigned int interval_ms = 1000 / interval;
        timer_next_tick = clock() + (interval_ms * CLOCKS_PER_SEC) / 1000;
        timer_started = true;

#ifdef DEBUGCLK
        printf("[TIMER] First tick initialized. Interval = %d ms | Next tick = %ld\n", interval_ms, timer_next_tick);
#endif
        return;
    }

    // Timer running — check if interval expired
    clock_t current_time = clock();
    if (current_time >= timer_next_tick) {

        // Overflow check: if DBA already set
        if (csr & DBA_BIT) {
            csr |= OF_BIT;
			bus(CLKCSR, &csr, WRITING, BYTE);  // Write back updated CSR
#ifdef DEBUGCLK
            printf("[TIMER] Overflow occurred. OF bit set.\n");
#endif
        }

        csr |= DBA_BIT;  // Set the Data Buffer Available flag
        bus(CLKCSR, &csr, WRITING, BYTE);  // Write back updated CSR

        // Schedule next tick
        unsigned char interval = dr;
        if (interval == 0) interval = 1;
        unsigned int interval_ms = 1000 / interval;
        timer_next_tick = current_time + (interval_ms * CLOCKS_PER_SEC) / 1000;

#ifdef DEBUGCLK
        printf("[TIMER] Timer expired. DBA bit set. Current: %ld | Next tick: %ld\n", current_time, timer_next_tick);
#endif

        // Optional interrupt triggering
        if (csr & IE_BIT) {
            trigger_interrupt(CLK_INTRP);
#ifdef DEBUGCLK
            printf("[TIMER] Interrupt would be triggered here (not implemented).\n");
#endif
        }
    }

    else {
        csr &= ~DBA_BIT;  // reset the Data Buffer Available flag
        bus(CLKCSR, &csr, WRITING, BYTE);  // Write back updated CSR
    }
}




unsigned char screen_output_buffer = 0;
clock_t screen_ready_time = 0;
bool screen_busy = false;

void check_screen() {
    //unsigned char* csr = &MEMORY_BYTE(SCRCSR);
    unsigned short csr = 0;
    //unsigned short temp = (unsigned char)csr;
	bus(SCRCSR,&csr, READING, BYTE);  // Read CSR register
    if (!(csr & ENA_BIT)) return;

    if (screen_busy && clock() >= screen_ready_time) {
        // Output the buffered character
        putchar(screen_output_buffer);
        fflush(stdout);

        screen_busy = false;
        csr |= DBA_BIT;  // Screen is ready for next char
        bus(SCRCSR,&csr, WRITING, BYTE);
#ifdef DEBUGSCR
        printf("Char '%c' flushed. DBA set.\n", screen_output_buffer);
#endif

        // Raise interrupt if enabled
        if (csr & IE_BIT) {
            trigger_interrupt(SCR_INTRP);
#ifdef DEBUGSCR
            printf("Interrupt would be triggered here.\n");
#endif
 
        }
    }
}

//void check_screen() {
//    if (!screen_busy && clock() >= screen_ready_time) {
//        write_to_screen(MEMORY_BYTE(SCRDR));
//        printf("%c", MEMORY_BYTE(SCRDR));
//        fflush(stdout);
//        MEMORY_BYTE(SCRCSR) |= DBA_BIT;  // Set DBA
//        screen_busy = false;
//    }
//}

void write_to_screen(unsigned char ch) {
    unsigned short csr = 0;
    //unsigned short temp = (unsigned char)csr;
    bus(SCRCSR, &csr, READING, BYTE);  // Read CSR register

    if (!(csr & ENA_BIT)) {
#ifdef DEBUGSCR
        printf("SCREEN not enabled. Ignoring write.\n");
#endif
        return;
    }

    // Save character and mark as busy
    screen_output_buffer = ch;
    screen_busy = true;

    // Clear DBA because we're writing
    csr &= ~DBA_BIT;
    bus(SCRCSR, &csr, WRITING, BYTE);  // Read CSR register
    // Start timer to emulate screen delay (~10ms)
    screen_ready_time = clock() + (100 * CLOCKS_PER_SEC) / 1000;

#ifdef DEBUGSCR
    printf("Char '%c' (0x%02X) written. Screen busy. DBA cleared. Ready at: %ld\n", ch, ch, screen_ready_time);
#endif
}


void check_keyboard() {
    if (_kbhit()) {
        char ch = _getch();
        unsigned short upd_reg = 0;
		bus(KBCSR, &upd_reg, READING, WORD);  // Read KB register
		upd_reg |= DBA_BIT;  // Set DBA

		bus(KBCSR, & upd_reg, WRITING, BYTE);  // Write to KBCSR
		bus(KBDR, (unsigned short *) &ch, WRITING, BYTE);  // Write to KBDR
        //MEMORY_BYTE(KBDR) = (unsigned char) ch;
        //MEMORY_BYTE(KBCSR) |= DBA_BIT;  // Set DBA

        // If IE is set, trigger interrupt
        if (upd_reg & IE_BIT) {
            trigger_interrupt(KB_INTRP);  // You’ll define this function
        }
    }
}


// Workning Key board
//void check_keyboard() {
//    if (_kbhit()) {
//        unsigned char ch = _getch();
//        MEMORY_BYTE(KBDR) = ch;
//        MEMORY_WORD(KBCSR) |= DBA_BIT; // Set DBA
//        kb_ready_time = clock();
//        kb_ready = true;
//    }
//}
//
//void clear_keyboard_dba_on_read() {
//    if (kb_ready && clock() - kb_ready_time > 5) { // Tiny debounce
//        MEMORY_WORD(KBCSR) &= ~DBA_BIT;
//        kb_ready = false;
//    }
//}
//
//void check_timer() {
//
//    unsigned char csr = MEMORY_BYTE(CLKCSR);   // Timer CSR
//    unsigned char dr = MEMORY_BYTE(CLKDR);     // Timer DR (interval rate)
//
//    // Step 1: Check if timer is enabled and is input
//    if ((csr & ENA_BIT) /*&& (csr & IO_BIT)*/) {
//        if (dr == 0) dr = 1; // default to 1 if unset
//
//        clock_t now = clock();
//        unsigned int interval_ms = 1000 / dr;  // Convert DR value to ms
//        clock_t ticks = (interval_ms * CLOCKS_PER_SEC) / 1000;
//
//        if (!timer_started) {
//            timer_next_tick = now + ticks;
//            timer_started = true;
//        }
//        else if (now >= timer_next_tick) {
//            // Timer expired — set DBA, and maybe OF
//            if (csr & DBA_BIT) {
//                csr |= OF_BIT;  // Set overflow if previous DBA not read
//            }
//            csr |= DBA_BIT;      // Set DBA
//            timer_next_tick = now + ticks;  // Reset countdown
//        }
//
//        MEMORY_BYTE(CLKCSR) = csr;  // Save back updated CSR
//    }
//    else {
//        timer_started = false;  // Not running
//    }
//}