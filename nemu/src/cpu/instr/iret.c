#include "cpu/instr.h"
/*
Put the implementations of `iret' instructions here.
*/

make_instr_func(iret) {
    OPERAND r; r.type = OPR_MEM; r.sreg = SREG_SS; r.data_size = 32;
    r.addr = cpu.esp; operand_read(&r); uint32_t new_eip = r.val; cpu.esp += 4;
    r.addr = cpu.esp; operand_read(&r); uint16_t new_cs = (uint16_t)(r.val & 0xFFFF); cpu.esp += 4;
    r.addr = cpu.esp; operand_read(&r); uint32_t new_eflags = r.val | 0x2; cpu.esp += 4;

    cpu.segReg[SREG_CS].val = new_cs; load_sreg(SREG_CS);

    cpu.eflags.val = new_eflags;
    cpu.eip = new_eip;

    return 0;
}