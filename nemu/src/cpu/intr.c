#include "cpu/intr.h"
#include "cpu/instr.h"
#include "memory/memory.h"

void raise_intr(uint8_t intr_no)
{
#ifdef IA32_INTR
// 	printf("Please implement raise_intr()");
// 	fflush(stdout);
// 	assert(0);
    OPERAND r; r.sreg = SREG_SS; r.type = OPR_MEM; r.data_size = 32;
    cpu.esp -= 4; r.val = cpu.eflags.val; r.addr = cpu.esp; operand_write(&r);
    cpu.esp -= 4; r.val = cpu.segReg[SREG_CS].val; r.addr = cpu.esp; operand_write(&r);
    cpu.esp -= 4; r.val = cpu.eip; r.addr = cpu.esp; operand_write(&r);
    GateDesc gate;
    uint32_t gate_addr = cpu.idtr.base + (uint32_t)intr_no * 8;
    gate.val[0] = laddr_read(gate_addr, 4);
    gate.val[1] = laddr_read(gate_addr + 4, 4);
    assert(gate.present == 1);
    if (gate.type == 0xE) cpu.eflags.IF = 0;
    uint32_t addr = ((uint32_t)gate.offset_31_16 << 16) | gate.offset_15_0;
    cpu.segReg[SREG_CS].val = gate.selector; load_sreg(SREG_CS);
    cpu.eip = addr; assert(addr != 0);
#endif
}

void raise_sw_intr(uint8_t intr_no)
{
	// return address is the next instruction
	cpu.eip += 2;
	raise_intr(intr_no);
}
