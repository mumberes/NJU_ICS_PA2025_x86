#include "cpu/instr.h"
#include "device/port_io.h"
/*
Put the implementations of `out' instructions here.
*/

static int calc(int wid) {
    OPERAND ra, rd;
    ra.type = OPR_REG; ra.addr = REG_EAX; ra.data_size = wid;
    rd.type = OPR_REG; rd.addr = REG_EDX; rd.data_size = 16;
    
    operand_read(&rd); operand_read(&ra);
    pio_write((uint16_t)rd.val, wid / 8, ra.val);
    return 1;
}

make_instr_func(out_b) {
    return calc(8);
}

make_instr_func(out_v) {
    return calc(data_size);
}