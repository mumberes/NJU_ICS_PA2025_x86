#include "memory/mmu/cache.h"
#include <stdlib.h>
#include <string.h>

extern uint32_t hw_mem_read(paddr_t paddr, size_t len);
extern void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);

struct Cache {
    bool valid;
    uint8_t value[64];
    uint32_t addr;
}way[1024];

// init the cache
void init_cache()
{
	// implement me in PA 3-1
	memset(way, 0, sizeof(way));
}

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data)
{
	// implement me in PA 3-1
	uint32_t addr_id = (paddr >> 13);
	uint32_t set_id = (paddr >> 6) & 0x7F;
    uint32_t offset = paddr & 0x3F;
    if(offset + len - 1 <= 63) { // one block
        hw_mem_write(paddr, len, data);
        for(int i = set_id << 3; i < (set_id + 1) << 3; i++)
            if(way[i].valid && way[i].addr == addr_id) {
                uint32_t tmp = data;
                for(int j = offset; j < offset + len; j++) {
                    way[i].value[j] = tmp & 0xFF;
                    tmp >>= 8;
                }
                return;
            }
        return;
    }
    // two blocks
    cache_write(paddr, 64 - offset, data & ((1 << (8 * (64 - offset))) - 1));
    cache_write(paddr + 64 - offset, len + offset - 64, data >> (8 * (64 - offset)));
}

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len)
{
	// implement me in PA 3-1
	uint32_t addr_id = (paddr >> 13);
	uint32_t set_id = (paddr >> 6) & 0x7F;
    uint32_t offset = paddr & 0x3F;
    if(offset + len - 1 <= 63) { // one block
        for(int i = set_id << 3; i < (set_id + 1) << 3; i++)
            if(way[i].valid && way[i].addr == addr_id) {
                uint32_t res = 0;
                for(int j = offset; j < offset + len; j++)
                    res |= (uint32_t)way[i].value[j] << (8 * (j - offset));
                return res;
            }
        uint32_t res = hw_mem_read(paddr, len);
        for(int i = set_id << 3; i < (set_id + 1) << 3; i++)
            if(!way[i].valid) {
                way[i].valid = true;
                way[i].addr = addr_id;
                uint32_t st_addr = (paddr >> 6) << 6;
                for(int j = 0; j < 64; j++) {
                    way[i].value[j] = hw_mem_read(st_addr + j, 1);
                }
                return res;
            }
        // why no mt19937???
        int rng = rand() % 8 + (set_id << 3);
        way[rng].valid = true;
        way[rng].addr = addr_id;
        uint32_t st_addr = (paddr >> 6) << 6;
        for(int j = 0; j < 64; j++) {
            way[rng].value[j] = hw_mem_read(st_addr + j, 1);
        }
        return res;
    }
	return cache_read(paddr, 64 - offset) + (cache_read(paddr + 64 - offset, len + offset - 64) << (8 * (64 - offset)));
}

