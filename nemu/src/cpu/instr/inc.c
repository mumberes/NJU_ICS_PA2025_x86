#include "cpu/instr.h"
/*
Put the implementations of `inc' instructions here.
*/

static void instr_execute_1op() {
    
    operand_read(&opr_src);
    // printf("%d\n", opr_src.val);
    uint32_t old_cf = cpu.eflags.CF;
    uint32_t res = alu_add(1, opr_src.val, opr_src.data_size);
    opr_src.val = res;
    operand_write(&opr_src);
    // printf("%d\n", opr_src.val);
    cpu.eflags.CF = old_cf;
}

make_instr_impl_1op(inc, r, v) 
make_instr_impl_1op(inc, rm, v)