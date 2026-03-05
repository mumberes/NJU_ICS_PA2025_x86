#include "cpu/intr.h"
#include "cpu/instr.h"

/*
Put the implementations of `int' instructions here.

Special note for `int': please use the instruction name `int_' instead of `int'.
*/
make_instr_func(int_) {
    // fprintf(stderr, "!!!!!!!!!!!!\n");
    OPERAND imm;
    imm.data_size = 8;
    imm.sreg = SREG_CS;
    imm.type = OPR_IMM;
    imm.addr = eip + 1;
    operand_read(&imm);
    // fprintf(stderr, "!!!!!!!!!!!!\n");
    // fprintf(stderr, "%d\n", imm.val);
    raise_sw_intr(imm.val);
    // fprintf(stderr, "!!!!!!!!!!!!\n");
    return 0; // no add!
}