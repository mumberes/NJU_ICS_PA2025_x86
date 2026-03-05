
#include "cpu/instr.h"
/*
Put the implementations of `lgdt' instructions here.
*/
make_instr_func(lidt) {
    
    int len = 1;
    OPERAND m;
    m.data_size = 16;
    len += modrm_rm(eip + 1, &m);
    
    operand_read(&m);
    cpu.idtr.limit = (uint16_t)m.val;
    
    m.addr += 2; 
    m.data_size = 32;
     
    operand_read(&m);
    cpu.idtr.base = m.val;
    
    return len;
}
