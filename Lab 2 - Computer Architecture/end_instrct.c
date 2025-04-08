/*
 * File Name: end_instruct.c
 * Created: 23rd March 2025
 * By: Kanav Tyagi
 *
 * Contains functions responsible for executing the last 3 instructions that is SET, CLR and CEX
 * 
 * 
 *
 * Set_cond: checks the instruction register and setts the needed bits in PSW
 * handle_update_psw: Get control when we need to decide between the SET and the CLR instruction and calls the needed function
 * clear_cond:  checks the instruction register and clears the needed bits in PSW
 * cex: checks the IR and gets the true count and the false count adn thee conddition cod, depending on the condition it changes the execution mode
 * check_cex_cond: gets the condition code adn depending on that returns the condition check
 * check_condi : checks the current execution state adn ddepending on the true count and false
				 count updates the state and returns weather or not the instruction needs to be executed or not 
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


// uncomment the line below to enable debug mode
// #define DEBUG

//ExecState Curent_Exec_State = NORMAL; // set the initial state to normal
//unsigned char True_Count = Initilizer; // set the initial value to 0
//unsigned char False_Count = Initilizer; // set the initial value to 0

CEX_State cex_state = { Initilizer }; // Global state register


// gets the needed bits from the instructio register
// and then sets them 
void Set_PSW(void) {
	// Ir has the insturction
#ifdef DEBUG
	printf("Seting the bits");
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %04X\n", psw.raw);
	printf("\n maskeing values : %04X\n", (Instruction_Register & SETPR_MASK));
#endif
	// get the bits that need to be modified from the instruction register
	// then or with PSW to set the needed bits
	psw.raw = (psw.raw | (Instruction_Register & PSW_FLAG_MASK));

	// also check if the priority is 7
	// if it is make sure the sleep bit is cleare. 
	if (psw.bits.currentPriority == Highest_Priority) {
		// cant set to sleep if priority is 7 
		// otherwise wont wake up
		psw.bits.SLP = FALSE;
		
	}

#ifdef DEBUG
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);

#endif

}


// this function gets calles when one of the PSW modification instruction is detected
// and then it calls the needed function
void handle_update_psw(void) {
#ifdef DEBUG
	printf("\n bit 6: %d", GET_BIT(Instruction_Register, SET_CLR_DECIDE_BIT));
#endif
	// if the SET_CLR_DECIDE_BIT is not set then we call the set cond funcion
	if (GET_BIT(Instruction_Register, SET_CLR_DECIDE_BIT)) {
		clear_PSW();
	}
	// if it is set then we will call the set function
	else {
		Set_PSW();
	}
}


// gets the needed bits from the instructio register
// and then clears them 
void clear_PSW(void) {

#ifdef DEBUG
	printf("Clearing \n");
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);
#endif
	// get the bits that need to be modified from the instruction register
	// and then flip them to get 0 for the bits that neeed to be cleared
	// then and with PSW
	psw.raw = psw.raw & ~(Instruction_Register & PSW_FLAG_MASK);

#ifdef DEBUG
	printf("\n after changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);
#endif

}


// this function checks the condition code and then checks that condition
// ans then makes us enter the rigth state
void cex(void) {
	unsigned char cond_code = CEX_COND(Instruction_Register); // getting the condition code 
	True_Count = GET_SSS(Instruction_Register); // resuing the macro for the source as both are in bit 3 - 5
	False_Count = GET_DDD(Instruction_Register); // resuing the macro for the source as both are in bit 0 - 2
#ifdef DEBUG
	printf("\nCondition_code = %d \nTrue count = %d \n False Count = %d\n", cond_code, True_Count, False_Count);
#endif

	bool cond_check = check_cex_cond(cond_code); // checking the condition


	// now depending on weather or not th econdition is true or false
	// we will need to change the state of the execution

	if (!cond_check) { // if the condition is false then we woudl enter the skip truth state 
		// this will lead to the execute false state
		Curent_Exec_State = SKIP_TRUTH;
	}
	else { // if the condition is true then we would enter the execute truth state 
		// this will lead to the skip false state
		Curent_Exec_State = EXEC_TRUTH;
	}

}


// this function takes in the condition code 
// adn then check s the needed flags and then returns
// check that weather the cndition is true or not
bool check_cex_cond(unsigned char Code) {

	switch (Code) {
	case CEX_EQ: return (ZERO == TRUE); 
	case CEX_NE: return (ZERO == FALSE);
	case CEX_CS: return (CARRY == TRUE);
	case CEX_CC: return (CARRY == FALSE);
	case CEX_MI: return (NEGATIVE == TRUE);
	case CEX_PL: return (NEGATIVE == FALSE);
	case CEX_VS: return (OverFlow == TRUE);
	case CEX_VC: return (OverFlow == FALSE);
	case CEX_HI: return ((CARRY == TRUE) && (ZERO == FALSE));
	case CEX_LS: return ((CARRY == FALSE) && (ZERO == TRUE));
	case CEX_GE: return (NEGATIVE == OverFlow);
	case CEX_LT: return (NEGATIVE != OverFlow);
	case CEX_GT: return ((ZERO == FALSE) && (NEGATIVE == OverFlow));
	case CEX_LE: return ((ZERO == TRUE) || (NEGATIVE != OverFlow));
	case CEX_TR: return TRUE;
	case CEX_FL: return FALSE;
	default:     return FALSE; // just in case of invalid code
	}



}



// this function controls the execution state
// normal means that either the CEX is not being used or 
// the conditions are met and the proper code has been either executed or skipped 
bool check_condi(void) {

	// running a swith case on the states 
	switch (Curent_Exec_State) {

	// if normal then we need to execute whichever instruciton 
	// thas has been detected
	case NORMAL:
#ifdef DEBUG
		printf("Normal\n");
#endif
		return TRUE;
		break;

	// if in the skip truth then we need to skip the 
	// code so we will not execute the code and will
	// retuen false to skip it
	case EXEC_TRUTH:
#ifdef DEBUG
		printf("EXEC_TRUTH\n");
#endif

		// we will check is the TRUE count is not 0
		// that should be the case always becaus of the way we have designes the state machine
		if (True_Count != FALSE) {
			True_Count--; // decrement the true count
			if (True_Count == FALSE) {	// if it has been discremented to 0 then we need to go to the skip false state
				Curent_Exec_State = SKIP_FALSE;
			}
			return TRUE;
		}
		break;

	// if in the skip false then we need to skip the 
	// code so we will not execute the code and will
	// retuen false to skip it
	case SKIP_FALSE:
#ifdef DEBUG
		printf("SKIP_FALSE\n");
#endif

		// we will check is the false count is not 0
		// that should be the case always becaus of the way we have designes the state machine
		if (False_Count != FALSE) {
			False_Count--; // decrement the false count 
			if (False_Count == FALSE) {// if it has been discremented to 0 then we need to go back to the normal state
				Curent_Exec_State = NORMAL; // restoring normal state 
			}
			return FALSE;
		}
		break;


	// if in the skip truth then we need to skip the 
	// code so we will not execute the code and will
	// retuen false to skip it
	case SKIP_TRUTH:
#ifdef DEBUG
		printf("SKIP_TRUTH\n");
#endif
		// we will check is the true count is not 0
		// that should be the case always becaus of the way we have designes the state machine
		if (True_Count != FALSE) {
			True_Count--; // decrement the true count
			if (True_Count == FALSE) { // if it has been discremented to 0 then we need to go to the EXEC_FALSE state
				Curent_Exec_State = EXEC_FALSE;
			}
			return FALSE; // returning false to skip the code
		}
		break;

	// if in the EXEC_FALSE then we need to execute the 
	// will retuen true
	case EXEC_FALSE:
#ifdef DEBUG
		printf("EXEC_FALSE\n");
#endif
		// we will check is the false count is not 0
		// that should be the case always becaus of the way we have designes the state machine
		if (False_Count != FALSE) {
			False_Count--; // decrement the false count
			if (False_Count == FALSE) {
				Curent_Exec_State = NORMAL; // if it has been discremented to 0 then we need to go back to the normal state
			}
			return TRUE;
		}
		break;
	}
}



void Set_Priority(void) {

	unsigned char new_priority = Instruction_Register & SETPR_MASK; // extract bits 0-2

#ifdef DEBUG
	printf("SETPRI instruction detected. New Priority: %d\n", new_priority);
	printf("Current Priority: %d\n", psw.bits.currentPriority);
#endif

	// Check for priority violation
	if (new_priority > CUR_PRI) {
		// Invalid: trying to raise priority
#ifdef DEBUG
		printf("Priority fault! Attempted to raise priority.\n");
#endif
		// Priority fault vector = 10
		// CHECO
		trigger_interrupt(Prio_Fault);
		
	}
	else if (CUR_PRI > new_priority){
		// Valid change: lower
		PREV_PRI = CUR_PRI; // update the prev priority
		CUR_PRI = new_priority; // update the current priority 
#ifdef DEBUG
		printf("Priority updated to %d\n", psw.bits.currentPriority);
#endif
	}
}


void Super_Call(void) {

	unsigned char vector = Instruction_Register & SVC_MASK;

#ifdef DEBUG
	printf("SVC instruction detected. Vector: %d\n", vector);
#endif
	
	unsigned short vector_psw_addr = IVT_BASE + (vector * VECTOR_SIZE);
	unsigned short vector_pc_addr = vector_psw_addr + VECTR_PC_ADDRESS_OFFSET;

	// Read PSW and PC for the ISR
	unsigned short new_pc;
	PSW new_psw = { Initilizer };
	bus(vector_psw_addr, &new_psw.raw, READING, WORD, TRUE);
	bus(vector_pc_addr, &new_pc, READING, WORD, TRUE);

#ifdef DEBUG
	printf("ISR PSW: %04X, ISR PC: %04X\n", new_psw, new_pc);
#endif

	//unsigned char new_priority = (new_psw >> 5) & 0x7;
	if (new_psw.bits.currentPriority <= CUR_PRI) {
		// Can't trap to same or lower priority
#ifdef DEBUG
		printf("Priority fault: attempted to trap to lower/equal priority.\n");
#endif

		// CHECO
		trigger_interrupt(Prio_Fault);
	}
	else {
	//
		trigger_interrupt(vector);

	}
}



