#include "cpu/instr.h"
/*
Put the implementations of `not' instructions here.
*/

static void instr_execute_1op() {
    operand_read(&opr_src);
    uint32_t msk = (0xFFFFFFFF) >> (32 - data_size);
    opr_src.val = msk & (~opr_src.val);
    // printf("%d %d %d\n", src, opr_dest.val, res);
    operand_write(&opr_src);
}

make_instr_impl_1op(not, rm, b)
make_instr_impl_1op(not, rm, v)