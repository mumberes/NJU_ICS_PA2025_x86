#include "cpu/instr.h"
/*
Put the implementations of `ret' instructions here.
*/

make_instr_func(ret_near) {
    OPERAND m;
    m.type = OPR_MEM; m.sreg = SREG_SS; m.data_size = 32; m.addr = cpu.esp;
    operand_read(&m);
    
    cpu.esp += 4;
    cpu.eip = m.val;
    
    print_asm_0("ret", "", 1);
    
    return 0;
}

make_instr_func(ret_near_imm16) {
    OPERAND m, rel;
    m.type = OPR_MEM; m.sreg = SREG_SS; m.data_size = 32; m.addr = cpu.esp;
    operand_read(&m);
    rel.type = OPR_IMM; rel.data_size = 16; rel.addr = eip + 1;
    operand_read(&rel);
    
    cpu.esp += 4;
    cpu.eip = m.val;
    
    cpu.esp += rel.val;
    
    print_asm_1("ret", "", 3, &rel);
    
    return 0;
}