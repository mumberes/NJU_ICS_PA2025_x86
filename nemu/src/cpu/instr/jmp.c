#include "cpu/instr.h"

make_instr_func(jmp_near)
{
    OPERAND rel;
    rel.type = OPR_IMM;
    rel.sreg = SREG_CS;
    rel.data_size = data_size;
    rel.addr = eip + 1;

    operand_read(&rel);

    int offset = sign_ext(rel.val, data_size);
    // thank Ting Xu from CS'17 for finding this bug
    print_asm_1("jmp", "", 1 + data_size / 8, &rel);

    cpu.eip += offset;

    return 1 + data_size / 8;
}

make_instr_func(jmp_far_imm) {
    int len = 1;
    OPERAND off;
    off.type = OPR_IMM;
    off.data_size = data_size;
    off.addr = eip + len;
    
    operand_read(&off);
    // why not instr_fetch
    
    len += off.data_size / 8;
    
    OPERAND sel;
    sel.type = OPR_IMM;
    sel.sreg = SREG_CS;
    sel.data_size = 16;
    sel.addr = eip + len;
    
    operand_read(&sel); 
    
    len += 2;
    cpu.eip = off.val;
    cpu.segReg[SREG_CS].val = (uint16_t)sel.val;
    load_sreg(SREG_CS);
    
    print_asm_2("jmp", "", len, &off, &sel);
    
    return 0;
}

make_instr_func(jmp_short) {
    OPERAND rel;
    rel.type = OPR_IMM;
    rel.sreg = SREG_CS;
    rel.data_size = 8;
    rel.addr = eip + 1;
    
    operand_read(&rel);
    
    int offset = sign_ext(rel.val, 8);
    print_asm_1("jmp", "", 2, &rel);
    cpu.eip += offset;
    
    return 1 + 1;
}

make_instr_func(jmp_near_indirect) {
    OPERAND rm; int len = 1;
    rm.data_size = data_size;
    len += modrm_rm(eip + 1, &rm);
    
    operand_read(&rm);

    cpu.eip = (data_size == 16) ? (rm.val & 0x0000FFFF) : rm.val;
    
    print_asm_1("jmp", "", len, &rm);
    
    return 0;
}

