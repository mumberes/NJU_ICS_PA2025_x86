#include "cpu/instr.h"
/*
Put the implementations of `sub' instructions here.
*/

static void instr_execute_2op() {
    operand_read(&opr_src);
    operand_read(&opr_dest);
    uint32_t src = opr_src.val;
    if (opr_src.type == OPR_IMM && opr_src.data_size != opr_dest.data_size) {
        src = sign_ext(src, opr_src.data_size);
    }
    uint32_t res = alu_sub(src, opr_dest.val, opr_dest.data_size);
    opr_dest.val = res;
    operand_write(&opr_dest); 
}

make_instr_impl_2op(sub, r, rm, b)
make_instr_impl_2op(sub, r, rm, v)
make_instr_impl_2op(sub, rm, r, b)
make_instr_impl_2op(sub, rm, r, v)
make_instr_impl_2op(sub, i, a, b)
make_instr_impl_2op(sub, i, a, v)
make_instr_impl_2op(sub, i, rm, b)
make_instr_impl_2op(sub, i, rm, v)
make_instr_impl_2op(sub, i, rm, bv)