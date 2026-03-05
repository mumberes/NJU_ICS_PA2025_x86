#ifndef __TRACE_H__
#define __TRACE_H__

#include <stdint.h>

void trace_record(uint32_t eip);
void trace_dump(void);

#endif
