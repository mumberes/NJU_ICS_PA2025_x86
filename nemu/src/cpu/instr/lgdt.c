#include "cpu/instr.h"
/*
Put the implementations of `lgdt' instructions here.
*/
make_instr_func(lgdt) {
    
    int len = 1;
    OPERAND m;
    m.type = OPR_MEM;
    m.sreg = SREG_DS;
    m.data_size = 16;
    len += modrm_rm(eip + 1, &m);
    
    operand_read(&m);
    cpu.gdtr.limit = (uint16_t)m.val;
    
    m.addr += 2; 
    m.data_size = 32;
     
    operand_read(&m);
    cpu.gdtr.base = m.val;
    
    return len;
}
