#include "cpu/cpu.h"
#include "memory/memory.h"
#include "cpu/reg.h"

extern uint8_t hw_mem[];

// return the linear address from the virtual address and segment selector
uint32_t segment_translate(uint32_t offset, uint8_t sreg)
{
	/* TODO: perform segment translation from virtual address to linear address
	 * by reading the invisible part of the segment register 'sreg'
	 */
	return cpu.segReg[sreg].base + offset;
}

// load the invisible part of a segment register
void load_sreg(uint8_t sreg)
{
	/* TODO: load the invisibile part of the segment register 'sreg' by reading the GDT.
	 * The visible part of 'sreg' should be assigned by mov or ljmp already.
	 */
	cpu.segReg[sreg].index = cpu.segReg[sreg].val >> 3;
    uint32_t addr = cpu.gdtr.base + 8 * cpu.segReg[sreg].index;
    // fprintf(stderr, "%x\n", cpu.gdtr.base);
    SegDesc segDesc;
    segDesc.val[0] = laddr_read(addr, 4);
    segDesc.val[1] = laddr_read(addr + 4, 4);
    /*uint32_t addr = cpu.gdtr.base + 8 * cpu.segReg[sreg].index;
    SegDesc *segDesc = (SegDesc*) (hw_mem + addr);*/
    // fprintf(stderr, "%x %x\n", cpu.gdtr.base, addr);
    assert(addr + 7 <= cpu.gdtr.base + cpu.gdtr.limit);
	uint32_t base = segDesc.base_31_24 * (1 << 24) + segDesc.base_23_16 * (1 << 16) + segDesc.base_15_0;
	uint32_t limit = segDesc.limit_19_16 * (1 << 16) + segDesc.limit_15_0;
	if (segDesc.granularity)
        limit = (limit << 12) | 0xFFF;
	cpu.segReg[sreg].base = base;
	cpu.segReg[sreg].limit = limit;
	cpu.segReg[sreg].type = segDesc.type;
	cpu.segReg[sreg].soft_use = segDesc.soft_use;
	cpu.segReg[sreg].privilege_level = segDesc.privilege_level;
}
