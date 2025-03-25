#include "Loader.h"
#include "Decode.h"
#include "Load_instruction.h"
#include "Branch_Inst.h"
#include "ALU.h"
#include "end_instruction.h"



#define DEBUG
ExecState Curent_Exec_State = NORMAL;
unsigned char True_Count = 0;
unsigned char False_Count = 0;


void Set_cond(void) {
	// Ir has the insturction
#ifdef DEBUG
	printf("Seting the bits");
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %04X\n", psw.raw);
	printf("\n maskeing values : %04X\n", (Instruction_Register & 0x001F));
#endif

	psw.raw = (psw.raw | (Instruction_Register & 0x001F));
	if (psw.bits.currentPriority == 7) {
		// cant set to sleep if priority is 7 
		// otherwise wont wake up
		GET_BIT(psw.raw, 3) == FALSE;
		
	}

#ifdef DEBUG
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);
	printf("\n Raw : %04X\n", (Instruction_Register & 0x001F));
#endif

}

void handle_update_psw(void) {
	printf("\n bit 6: %d", GET_BIT(Instruction_Register, 6));
	if (GET_BIT(Instruction_Register, 6)) {
		clear_cond();
	}
	else {
		Set_cond();
	}
}

void clear_cond(void) {

#ifdef DEBUG
	printf("Clearing \n");
	printf("\n before changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);
#endif
	psw.raw = psw.raw & ~(Instruction_Register & 0x001F);

#ifdef DEBUG
	printf("\n after changing");
	print_PSW();
	printf("\n Raw : %4X\n", psw.raw);
#endif

}



void cex(void) {
	unsigned char cond_code = (Instruction_Register >> 0x0F); // getting the condition code 
	True_Count = GET_SSS(Instruction_Register); // resuing the macro for the source as both are in bit 3 - 5
	False_Count = GET_DDD(Instruction_Register); // resuing the macro for the source as both are in bit 0 - 2
#ifdef DEBUG
	printf("\nCondition_code = %d \nTrue count = %d \n False Count = %d\n", cond_code, True_Count, False_Count);
#endif

	bool check_cond = check_cex_cond(cond_code);


	// need to execute only the false part
	if (!check_cond) {
		// we will enter the skip truth state 
		Curent_Exec_State = SKIP_TRUTH;
	}
	else {
		Curent_Exec_State = EXEC_TRUTH;
	}

}

bool check_cex_cond(unsigned char Code) {

	switch (Code) {
	case CEX_EQ: return (ZERO == 1);
	case CEX_NE: return (ZERO == 0);
	case CEX_CS: return (CARRY == 1);
	case CEX_CC: return (CARRY == 0);
	case CEX_MI: return (NEGATIVE == 1);
	case CEX_PL: return (NEGATIVE == 0);
	case CEX_VS: return (OverFlow == 1);
	case CEX_VC: return (OverFlow == 0);
	case CEX_HI: return ((CARRY == 1) && (ZERO == 0));
	case CEX_LS: return ((CARRY == 0) && (ZERO == 1));
	case CEX_GE: return (NEGATIVE == OverFlow);
	case CEX_LT: return (NEGATIVE != OverFlow);
	case CEX_GT: return ((ZERO == 0) && (NEGATIVE == OverFlow));
	case CEX_LE: return ((ZERO == 1) || (NEGATIVE != OverFlow));
	case CEX_TR: return TRUE;
	case CEX_FL: return FALSE;
	default:     return FALSE; // just in case of invalid code
	}



}

bool check_condi(void) {

	switch (Curent_Exec_State) {
	case NORMAL:
#ifdef DEBUG
		printf("Normal\n");
#endif
		return TRUE;
		break;
	case EXEC_TRUTH:
#ifdef DEBUG
		printf("EXEC_TRUTH\n");
#endif
		if (True_Count != 0) {
			True_Count--;
			if (True_Count == 0) {
				Curent_Exec_State = SKIP_FALSE;
			}
			return TRUE;
		}
		break;
	case SKIP_FALSE:
#ifdef DEBUG
		printf("SKIP_FALSE\n");
#endif
		if (False_Count != 0) {
			False_Count--;
			if (False_Count == 0) {
				Curent_Exec_State = NORMAL;
			}
			return FALSE;
		}
		break;
	case SKIP_TRUTH:
#ifdef DEBUG
		printf("SKIP_TRUTH\n");
#endif
		if (True_Count != 0) {
			True_Count--;
			if (True_Count == 0) {
				Curent_Exec_State = EXEC_FALSE;
			}
			return FALSE;
		}
		break;
	case EXEC_FALSE:
#ifdef DEBUG
		printf("EXEC_FALSE\n");
#endif
		if (False_Count != 0) {
			False_Count--;
			if (False_Count == 0) {
				Curent_Exec_State = NORMAL;
			}
			return TRUE;
		}
		break;
	}
}