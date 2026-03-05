#include "cpu/cpu.h"
#include "memory/memory.h"

// translate from linear address to physical address
paddr_t page_translate(laddr_t laddr)
{
#ifndef TLB_ENABLED
    // if (cpu.cr0.pg == 0) return laddr;
	//printf("\nPlease implement page_translate()\n");
	//fflush(stdout);
	//assert(0);
	uint32_t dir = (laddr >> 22) & 0x3ff;
	uint32_t tbl = (laddr >> 12) & 0x3ff;
	uint32_t off = laddr & 0xfff;
	
	paddr_t pde_pa = (cpu.cr3.pdbr << 12) + dir * 4;
	
	// fprintf(stderr, "pde:pa %x\n", pde_pa);
	assert(pde_pa < MEM_SIZE_B);
	
    PDE pde; pde.val = paddr_read(pde_pa, 4);
    
    if(!pde.present) {
        fprintf(stderr, "laddr=%08x dir=%u cr3=%08x pdbr=%08x\n",
        laddr, (laddr>>22)&0x3ff, cpu.cr3.val, cpu.cr3.val & 0xfffff000);
        fprintf(stderr, "pde: %x\n", pde_pa);
    }
    assert(pde.present == 1);
    
    paddr_t pte_pa = (pde.page_frame << 12) + tbl * 4;
    
    // fprintf(stderr, "pte:pa %x\n", pte_pa);
    assert(pte_pa < MEM_SIZE_B);
    
    PTE pte; pte.val = paddr_read(pte_pa, 4);
    
    if (!pte.present) {
       // trace_dump();
        fprintf(stderr, "PAGEFAULT: laddr=%08x cr3=%08x pte_pa=%08x pte=%08x\n",
              laddr, cpu.cr3.val, pte_pa, pte.val);
        assert(0);
    }
    assert(pte.present == 1);
    
    /*
	PDE* pde = (PDE*) (hw_mem + (cpu.cr3.pdbr << 12) + dir * sizeof(PDE));
	PTE* pte = (PTE*) (hw_mem + (pde -> page_frame << 12) + tbl * sizeof(PTE));
	*/
	
	return (pte.page_frame << 12) | off;
	
#else
	return tlb_read(laddr) | (laddr & PAGE_MASK);
#endif
}
