#include "cpu/instr.h"
/*
Put the implementations of `push' instructions here.
*/
static inline void push_stack(uint32_t val) {
    OPERAND m;
    m.type = OPR_MEM;
    m.sreg = SREG_SS;
    m.data_size = data_size;

    if (data_size == 16) {
        uint32_t sp = cpu.esp & 0xFFFF;
        sp -= 2;
        m.addr = sp;
        m.val = val & 0xFFFF;
        operand_write(&m);
        cpu.esp = (cpu.esp & 0xFFFF0000) | (sp & 0xFFFF);
    } else {
        cpu.esp -= 4;
        m.addr = cpu.esp;
        m.val = val;
        operand_write(&m);
    }
}

static void instr_execute_1op() {
    operand_read(&opr_src);
    uint32_t val = opr_src.val;
    if (opr_src.type == OPR_IMM && opr_src.data_size == 8) {
        val = sign_ext(val, data_size);
    }
    push_stack(val);
}

make_instr_impl_1op(push, r, v)
make_instr_impl_1op(push, rm, v)
make_instr_impl_1op(push, i, v)
make_instr_impl_1op(push, i, b)

make_instr_func(pusha) {
    
    assert(data_size == 32);
    
    uint32_t old_esp = cpu.esp;
    push_stack(cpu.eax);
    push_stack(cpu.ecx);
    push_stack(cpu.edx);
    push_stack(cpu.ebx);
    push_stack(old_esp);
    push_stack(cpu.ebp);
    push_stack(cpu.esi);
    push_stack(cpu.edi);
    print_asm_0("pusha", "", 1);
    return 1;
}