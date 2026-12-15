#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);

extern void (*D_800FB2A0[])(void*);
extern void (*D_800FB2AC[])(void*);
extern void (*D_800FB2B8[])(void*);
extern void (*D_800FB2C4[])(void*);
extern void (*D_800FB2D0[])(void*);
extern void (*D_800FB2DC[])(void*);

void func_800EF2EC(u8* self) {
    if (*(s32*)(self + 0x84) == 0 && self[0x70] == 0) {
        func_8002EE10(self);
    }
    self[3] = 0;
    switch ((s8)self[2]) {
    case 0:
        D_800FB2A0[(s8)self[4]](self);
        break;
    case 1:
        D_800FB2AC[(s8)self[4]](self);
        break;
    case 2:
        D_800FB2B8[(s8)self[4]](self);
        break;
    case 3:
        D_800FB2C4[(s8)self[4]](self);
        break;
    case 4:
        D_800FB2D0[(s8)self[4]](self);
        break;
    case 5:
        D_800FB2DC[(s8)self[4]](self);
        break;
    }
}
