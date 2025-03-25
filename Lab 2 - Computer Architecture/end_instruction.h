#pragma once

// file for instructions for the last few instruction 

typedef enum {
    CEX_EQ, CEX_NE, CEX_CS, CEX_CC, CEX_MI, CEX_PL, CEX_VS,
    CEX_VC, CEX_HI, CEX_LS, CEX_GE, CEX_LT, CEX_GT, CEX_LE,
    CEX_TR, CEX_FL
}CEX_Cond;

typedef enum {
    NORMAL,
    EXEC_TRUTH,
    SKIP_TRUTH,
    EXEC_FALSE,
    SKIP_FALSE
} ExecState;


extern ExecState Curent_Exec_State;
extern unsigned char True_Count;
extern unsigned char False_Count;

extern void Set_cond(void);
extern void handle_update_psw(void);
extern void clear_cond(void);
extern void cex(void);
extern bool check_cex_cond(unsigned char Code);
extern bool check_condi(void);
