#include "PADV-NEXT/predefines.hpp"
#include "PADV-NEXT/ExecContext.h"

// More CallsPerSecond = Less Calls. Basically inverted... Think 30 = 2 Calls/s
extern "C" bool CallSpacer(int callsPerSecond)
{
    return callsPerSecond && (Context.mFrameTimer % callsPerSecond == 0);
}

extern "C" u32 *GetMemberFromOffset(void *object, u32 offset)
{
    return (u32*)((unsigned char *)object + offset);
}
