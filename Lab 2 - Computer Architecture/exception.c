/*
 * File Name: exception.c
 * Created: 3rd April 2025
 * By: Kanav Tyagi
 *
 * Contains functions responsible for initializing devices 
 *
 *
 * init_devices_and_psw: enables the devices and sets the PSW to the highest priority at the start of the [rpgram 
 */

#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "Suplement.h"
#include "end_instruction.h"
#include "Cache.h"
#include "device.h"
#include "inturupt.h"



void init_devices_and_psw(void) {
    // Set Clock: ENA = 1, I/O = 1
    MEMORY_BYTE(CLKCSR) |= (ENA_BIT | IO_BIT);

    // Set Keyboard: ENA = 1, I/O = 1
    MEMORY_BYTE(KBCSR) |= (ENA_BIT | IO_BIT);

    // Set Screen: ENA = 1, I/O = 0
    MEMORY_BYTE(SCRCSR) |= ENA_BIT;
    MEMORY_BYTE(SCRCSR) &= ~IO_BIT;
    MEMORY_BYTE(SCRCSR) |= DBA_BIT;

    // Set PSW current priority to 7 (bits 5..7)
    CUR_PRI = Highest_Priority;
    printf("Devices initialized with interrupts.\n");
    printf("PSW priority set to 7.\n");

}