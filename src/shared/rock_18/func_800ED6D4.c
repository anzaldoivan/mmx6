#include "common.h"

struct X4_QuadObj;
struct X4_QuadObj* alloc_class6_slot(void);

void func_800ED6D4(s32 arg0) {
    s32 idx;
    s32 one;
    s32 sixteen;
    s32 step;
    s32 t;
    u8* p;

    idx = 0;
    one = 1;
    sixteen = 0x10;
    step = 0x10000;
    do {
        p = (u8*)alloc_class6_slot();
        if (p != 0) {
            p[0] = one;
            p[1] = sixteen;
            p[2] = idx;
            *(s32*)(p + 0x5C) = arg0;
        }
        t = step;
        step += 0x10000;
        idx = t >> 16;
    } while (idx < 0x10);
}
