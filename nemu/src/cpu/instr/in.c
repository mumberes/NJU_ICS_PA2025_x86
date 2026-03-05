#include "cpu/instr.h"
#include "device/port_io.h"
/*
Put the implementations of `in' instructions here.
*/

static int calc(int wid) {
    OPERAND ra, rd;
    ra.type = OPR_REG; ra.addr = (wid == 32 ? REG_EAX : (wid == 16 ? REG_AX : REG_AL)); ra.data_size = wid;
    // 是不是其实应该判一下eax/ax/al
    rd.type = OPR_REG; rd.addr = (wid == 32 ? REG_EDX : (wid == 16 ? REG_DX : REG_DL)); rd.data_size = 16;
    
    operand_read(&rd);
    ra.val = pio_read((uint16_t)rd.val, wid / 8);
    /*if(ra.val == 0x55892404)
        printf("%x\n", cpu.eip);*/
    operand_write(&ra);
    /*if(ra.val == 0x55892404)
        printf("%x\n", ra.val);*/
    return 1;
}

make_instr_func(in_b) {
    return calc(8);
}

make_instr_func(in_v) {
    return calc(data_size);
}