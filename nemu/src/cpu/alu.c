#include "cpu/cpu.h"

void set_CF(uint32_t src, uint32_t dest, uint32_t res, bool carry, bool minus) {
    if(!minus) {
        cpu.eflags.CF = (res < src) || (res < dest) || (carry && (res == src || res == dest));   
    }
    else {
        src = (~src) + 1;
        cpu.eflags.CF = (src > dest) || (src == dest && carry);
    }
}

void set_ZF(uint32_t res) {
	cpu.eflags.ZF = (res == 0);
}

void set_SF(uint32_t res) {
	cpu.eflags.SF = (res >> 31);
}

void set_OF(uint32_t src, uint32_t dest, uint32_t res, bool carry, bool minus, size_t data_size) {
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	uint32_t ss = (src >> 31), sd = (dest >> 31), sr = (res >> 31);
	if(minus) {
	    if(src == 0x80000000) {
	        ss ^= 1;
	    }
	}
	if(ss != sd) {
		cpu.eflags.OF = 0;
	}
	else {
		cpu.eflags.OF = (sr != ss);
	}
	if(minus && carry) {
	    // 0 0x80000000 1
	    if(carry && (ss || sd) && (res & msk) == (msk >> 1)) {
	        cpu.eflags.OF = 1;
	    }
	    // 0 0 1
	    if(!src && !dest) {
	        cpu.eflags.OF = 0;
	    }
	}
}

void set_PF(uint32_t res) {
	cpu.eflags.PF = __builtin_parity(res & 0xFF) ^ 1;
}

void set_res(uint32_t res) {
    set_ZF(res);
	set_SF(res);
	set_PF(res);
}
void set_all(uint32_t src, uint32_t dest, uint32_t res, bool carry, bool minus, size_t data_size) {
	set_CF(src, dest, res, carry, minus);
	set_OF(src, dest, res, carry, minus, data_size);
	set_res(res);
}

uint32_t alu_add(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_add(src, dest, data_size);
#else
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	src = sign_ext(src & msk, data_size);
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = sign_ext((src + dest) & msk, data_size);
    set_all(src, dest, res, 0, 0, data_size);
    return res & msk;
	/*printf("\e[0;31mPlease implement me at alu.c\e[0m\n");
	fflush(stdout);
	assert(0);
	return 0;*/
#endif
}

uint32_t alu_adc(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_adc(src, dest, data_size);
#else
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	src = sign_ext(src & msk, data_size);
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = sign_ext((src + dest + cpu.eflags.CF) & msk, data_size);
    set_all(src, dest, res, cpu.eflags.CF, 0, data_size);
    return res & msk;
#endif
}

uint32_t alu_sub(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sub(src, dest, data_size);
#else
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
    src = sign_ext(src & msk, data_size);
    src = (~src) + 1;
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = sign_ext((dest + src) & msk, data_size);
    set_all(src, dest, res, 0, 1, data_size);
    return res & msk;
#endif
}

uint32_t alu_sbb(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sbb(src, dest, data_size);
#else
    bool tmp = cpu.eflags.CF;
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	// printf("%d %d\n", src & msk, dest & msk);
	// fflush(stdout);
    src = sign_ext(src & msk, data_size);
    src = (~src) + 1;
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = sign_ext((dest + src - tmp) & msk, data_size);
    set_all(src, dest, res, tmp, 1, data_size);
    // printf("%d %d %d %d\n", src, dest, res & msk, cpu.eflags.OF);
    // fflush(stdout);
    return res & msk;
#endif
}

uint64_t alu_mul(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mul(src, dest, data_size);
#else
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	uint64_t res = (uint64_t)(src & msk) * (uint64_t)(dest & msk);
	if((res >> data_size) != 0) {
	    cpu.eflags.OF = cpu.eflags.CF = 1;
	}
	else {
	    cpu.eflags.OF = cpu.eflags.CF = 0;
	}
	return res;
#endif
}

int64_t alu_imul(int32_t src, int32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imul(src, dest, data_size);
#else
    int32_t msk = 0xFFFFFFFF >> (32 - data_size);
	int64_t res = sign_ext_64((src & msk), data_size) * sign_ext_64((dest & msk), data_size);
	return res;
#endif
}

// need to implement alu_mod before testing
uint32_t alu_div(uint64_t src, uint64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_div(src, dest, data_size);
#else
	if(src == 0) {
	    assert(0);
	    return 0;
	}
	uint64_t res = dest / src;
	return res;
#endif
}

// need to implement alu_imod before testing
int32_t alu_idiv(int64_t src, int64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_idiv(src, dest, data_size);
#else
	if(src == 0) {
	    assert(0);
	    return 0;
	}
	int64_t res = dest / src;
	return res;
#endif
}

uint32_t alu_mod(uint64_t src, uint64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mod(src, dest);
#else
	if(src == 0) {
	    assert(0);
	    return 0;
	}
	uint32_t res = dest % src;
	return res;
#endif
}

int32_t alu_imod(int64_t src, int64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imod(src, dest);
#else
	if(src == 0) {
	    assert(0);
	    return 0;
	}
	int32_t res = dest % src;
	return res;
#endif
}

uint32_t alu_and(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_and(src, dest, data_size);
#else
    uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	src = sign_ext(src & msk, data_size);
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = src & dest;
    set_all(src, dest, res, 0, 0, data_size);
    cpu.eflags.OF = cpu.eflags.CF = 0;
    return res & msk;
#endif
}

uint32_t alu_xor(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_xor(src, dest, data_size);
#else
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	src = sign_ext(src & msk, data_size);
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = src ^ dest;
    set_all(src, dest, res, 0, 0, data_size);
    cpu.eflags.OF = cpu.eflags.CF = 0;
    return res & msk;
#endif
}

uint32_t alu_or(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_or(src, dest, data_size);
#else
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	src = sign_ext(src & msk, data_size);
	dest = sign_ext(dest & msk, data_size);
    uint32_t res = src | dest;
    set_all(src, dest, res, 0, 0, data_size);
    cpu.eflags.OF = cpu.eflags.CF = 0;
    return res & msk;
#endif
}

uint32_t alu_shl(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shl(src, dest, data_size);
#else
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	uint32_t tmp = src & msk, res = dest & msk;
	// cpu.eflags.CF = 0;
	while(tmp) {
	    cpu.eflags.CF = (res >> (data_size - 1)) & 1;
	    res <<= 1;
	    tmp--;
	}
    set_res(sign_ext(res, data_size));
    if((src & msk) == 1) {
        cpu.eflags.OF = (dest & msk) >> (data_size - 1);
    }
    // printf("%d %d %d %d %d\n", src, dest, data_size, res, cpu.eflags.CF);
    return res & msk;
#endif
}

uint32_t alu_shr(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shr(src, dest, data_size);
#else
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	uint32_t tmp = src & msk, res = dest & msk;
	while(tmp) {
	    cpu.eflags.CF = res & 1;
	    res >>= 1;
	    tmp--;
	}
    set_res(sign_ext(res, data_size));
    return res & msk;
#endif
}

uint32_t alu_sar(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sar(src, dest, data_size);
#else
	uint32_t msk = 0xFFFFFFFF >> (32 - data_size);
	uint32_t tmp = src & msk, res = dest & msk;
	uint32_t msb = (dest & msk) & (1 << (data_size - 1));
	while(tmp) {
	    cpu.eflags.CF = res & 1;
	    res >>= 1;
	    res |= msb;
	    tmp--;
	}
    set_res(sign_ext(res, data_size));
    return res & msk;
#endif
}

uint32_t alu_sal(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sal(src, dest, data_size);
#else
	return alu_shl(src, dest, data_size);
#endif
}
