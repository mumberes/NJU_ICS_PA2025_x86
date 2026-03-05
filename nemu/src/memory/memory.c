#include "nemu.h"
#include "cpu/cpu.h"
#include "memory/memory.h"
#include "device/mm_io.h"
#include <memory.h>
#include <stdio.h>

uint8_t hw_mem[MEM_SIZE_B];

static inline uint32_t mask_len(uint32_t x, size_t len) {
  return x & (~0u >> ((4 - len) * 8));
}

uint32_t hw_mem_read(paddr_t paddr, size_t len)
{
	uint32_t ret = 0;
	memcpy(&ret, hw_mem + paddr, len);
	return ret;
}

void hw_mem_write(paddr_t paddr, size_t len, uint32_t data)
{
	memcpy(hw_mem + paddr, &data, len);
}

uint32_t paddr_read(paddr_t paddr, size_t len) {
    uint32_t ret;
#ifdef HAS_DEVICE_VGA
    int id = is_mmio(paddr);
    if (id != -1) {
        ret = mmio_read(paddr, len, id);
        return mask_len(ret, len);
    }
#endif

#ifdef CACHE_ENABLED
    ret = cache_read(paddr, len);
#else
    ret = hw_mem_read(paddr, len);
#endif
    return mask_len(ret, len);
}

void paddr_write(paddr_t paddr, size_t len, uint32_t data)
{
    #ifdef HAS_DEVICE_VGA
	    int id = is_mmio(paddr);
	    if(id != -1) {
	        mmio_write(paddr, len, data, id);
	        return;
	    }
	#endif
	
	#ifdef CACHE_ENABLED
		cache_write(paddr, len, data);    // 通过cache进行写
    #else
		hw_mem_write(paddr, len, data);
    #endif
}

uint32_t laddr_read(laddr_t laddr, size_t len)
{
    #ifdef IA32_PAGE
        if (!cpu.cr0.pg) {
            return paddr_read(laddr, len);
        }
        if ((laddr & 0xfff) + len > 0x1000) {
            uint32_t next_page = (laddr & ~0xfff) + 0x1000;
            uint32_t len1 = next_page - laddr;
            uint32_t low  = paddr_read(page_translate(laddr), len1);
            uint32_t high = paddr_read(page_translate(next_page), len - len1);
            return low | (high << (8 * len1));
        }
        else {
              return paddr_read(page_translate(laddr), len);
        }
    #else
	    return paddr_read(laddr, len);
	#endif
}

void laddr_write(laddr_t laddr, size_t len, uint32_t data)
{
    #ifdef IA32_PAGE
        if(!cpu.cr0.pg) {
            return paddr_write(laddr, len, data);
        }
        if((laddr & 0xfff) + len > 0x1000) {
            uint32_t next_page = (laddr & ~0xfff) + 0x1000;
            uint32_t len1 = next_page - laddr;
            paddr_write(page_translate(laddr), len1, data);
            paddr_write(page_translate(next_page), len - len1, data >> (8 * len1)); // 写错这个是真没绷住
        }
        else {
            paddr_write(page_translate(laddr), len, data);
        }
    #else
	    paddr_write(laddr, len, data);
	#endif
}

uint32_t vaddr_read(vaddr_t vaddr, uint8_t sreg, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
	#ifdef IA32_SEG
	    laddr_t laddr = vaddr;
	    if(cpu.cr0.pe == 1) {
	        laddr = segment_translate(vaddr, sreg);
	    }
	    return laddr_read(laddr, len);
    #else
	    return laddr_read(vaddr, len);
	#endif
}

void vaddr_write(vaddr_t vaddr, uint8_t sreg, size_t len, uint32_t data)
{
	assert(len == 1 || len == 2 || len == 4);
	#ifdef IA32_SEG
	    laddr_t laddr = vaddr;
	    if(cpu.cr0.pe == 1) {
	        laddr = segment_translate(vaddr, sreg);
	    }
	    laddr_write(laddr, len, data);
	#else
	    laddr_write(vaddr, len, data);
	#endif
}

void init_mem()
{
	// clear the memory on initiation
	#ifdef CACHE_ENABLED
	init_cache();                             // 初始化cache
    #endif
    #ifdef TLB_ENABLED
    	make_all_tlb();
    	init_all_tlb();
    #endif

}

uint32_t instr_fetch(vaddr_t vaddr, size_t len)
{
	assert(len == 1 || len == 2 || len == 4);
	return vaddr_read(vaddr, SREG_CS, len);
}

uint8_t *get_mem_addr()
{
	return hw_mem;
}
