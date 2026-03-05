#include "cpu/instr.h"
/*
Put the implementations of `adc' instructions here.
*/

static void instr_execute_2op() {
    operand_read(&opr_src);
    operand_read(&opr_dest);
    uint32_t src = opr_src.val;
    if (opr_src.type == OPR_IMM && opr_src.data_size != opr_dest.data_size) {
        src = sign_ext(src, opr_src.data_size);
    }
    uint32_t res = alu_adc(src, opr_dest.val, opr_dest.data_size);
    // printf("%d %d %d\n", src, opr_dest.val, res);
    opr_dest.val = res;
    operand_write(&opr_dest); 
}

make_instr_impl_2op(adc, r, rm, b)
make_instr_impl_2op(adc, r, rm, v)
make_instr_impl_2op(adc, rm, r, b)
make_instr_impl_2op(adc, rm, r, v)
make_instr_impl_2op(adc, i, a, b)
make_instr_impl_2op(adc, i, a, v)
make_instr_impl_2op(adc, i, rm, b)
make_instr_impl_2op(adc, i, rm, v)
make_instr_impl_2op(adc, i, rm, bv)