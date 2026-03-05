#include "cpu/instr.h"
/*
Put the implementations of `call' instructions here.
*/

static inline void push32(uint32_t val) {
    cpu.esp -= 4;
    OPERAND m;
    m.type = OPR_MEM;
    m.sreg = SREG_SS;
    m.data_size = 32;
    m.addr = cpu.esp;
    m.val = val;
    operand_write(&m);
}


make_instr_func(call_near) {
    OPERAND rel;
    int len = 1;
    rel.type = OPR_IMM;
    rel.sreg = SREG_CS;
    rel.data_size = data_size;
    rel.addr = eip + len;
    len += rel.data_size / 8;
    
    operand_read(&rel);
    int32_t offset = sign_ext(rel.val, data_size);
    
    uint32_t ret = eip + len;
    push32(ret);
    
    print_asm_1("call", "", len, &rel);
    
    cpu.eip += offset;
    
    return len;
}

make_instr_func(call_near_indirect) {
    int len = 1;
    OPERAND rm;
    rm.data_size = data_size;
    len += modrm_rm(eip + 1, &rm);
    operand_read(&rm);
    
    uint32_t ret = eip + len;
    push32(ret);
    
    print_asm_1("call", "", len, &rm);
    
    cpu.eip = (data_size == 16) ? (rm.val & 0xFFFF) : rm.val;
    
    return 0;
}