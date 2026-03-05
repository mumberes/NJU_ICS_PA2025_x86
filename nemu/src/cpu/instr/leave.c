#include "cpu/instr.h"
/*
Put the implementations of `leave' instructions here.
*/
make_instr_func(leave) {
    cpu.esp = cpu.ebp;
    OPERAND m;
    m.type = OPR_MEM; m.sreg = SREG_SS; m.data_size = 32; m.addr = cpu.esp;
    operand_read(&m);
    cpu.ebp = m.val;
    cpu.esp += 4;
    print_asm_0("leave", "", 1);
    return 1;
}