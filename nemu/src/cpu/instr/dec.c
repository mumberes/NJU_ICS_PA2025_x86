#include "cpu/instr.h"
/*
Put the implementations of `dec' instructions here.
*/
static void instr_execute_1op() {
    operand_read(&opr_src);
    uint32_t old_cf = cpu.eflags.CF;
    uint32_t res = alu_sub(1, opr_src.val, opr_src.data_size);
    opr_src.val = res;
    cpu.eflags.CF = old_cf;
    operand_write(&opr_src);
}

make_instr_impl_1op(dec, r, v) 
make_instr_impl_1op(dec, rm, v)