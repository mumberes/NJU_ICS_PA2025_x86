#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/

static inline uint32_t pop_stack() {
    OPERAND m;
    m.type = OPR_MEM;
    m.sreg = SREG_SS;
    m.data_size = data_size;

    uint32_t addr;
    if (data_size == 16) {
        addr = cpu.esp & 0xFFFF;
    } else {
        addr = cpu.esp;
    }

    m.addr = addr;
    operand_read(&m);

    if (data_size == 16) {
        addr += 2;
        cpu.esp = (cpu.esp & 0xFFFF0000) | (addr & 0xFFFF);
    } else {
        cpu.esp += 4;
    }

    return m.val;
}

make_instr_func(pop_r_v) {
    OPERAND r;
    uint32_t val = pop_stack();

    r.type = OPR_REG;
    r.data_size = data_size;
    r.addr = opcode & 0x7;
    r.val = val;
    operand_write(&r);

    print_asm_1("pop", (data_size == 16 ? "w" : "l"), 1, &r);
    return 1;
}

make_instr_func(popa) {
    OPERAND m;
    m.type = OPR_MEM;
    m.sreg = SREG_SS;
    m.data_size = data_size;

    if (data_size == 16) {
        uint32_t sp = cpu.esp & 0xFFFF;

        m.addr = sp;
        // pop DI
        operand_read(&m);
        cpu.edi = (cpu.edi & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        m.addr = sp;
        // pop SI
        operand_read(&m);
        cpu.esi = (cpu.esi & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        m.addr = sp;
        // pop BP
        operand_read(&m);
        cpu.ebp = (cpu.ebp & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        // 跳过原来的 SP
        sp += 2;

        m.addr = sp;
        // pop BX
        operand_read(&m);
        cpu.ebx = (cpu.ebx & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        m.addr = sp;
        // pop DX
        operand_read(&m);
        cpu.edx = (cpu.edx & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        m.addr = sp;
        // pop CX
        operand_read(&m);
        cpu.ecx = (cpu.ecx & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        m.addr = sp;
        // pop AX
        operand_read(&m);
        cpu.eax = (cpu.eax & 0xFFFF0000) | (m.val & 0xFFFF);
        sp += 2;

        cpu.esp = (cpu.esp & 0xFFFF0000) | (sp & 0xFFFF);
    } else {
        m.data_size = 32;
        m.addr = cpu.esp;

        operand_read(&m);
        cpu.edi = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.esi = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.ebp = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        // 跳过原 ESP
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.ebx = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.edx = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.ecx = m.val;
        cpu.esp += 4;
        m.addr += 4;

        operand_read(&m);
        cpu.eax = m.val;
        cpu.esp += 4;
    }

    print_asm_0("popa", "", 1);
    return 1;
}