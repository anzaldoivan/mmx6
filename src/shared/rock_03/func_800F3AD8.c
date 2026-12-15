#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);

extern void (*D_800F7D78[])(void*);
extern void (*D_800F7D84[])(void*);
extern void (*D_800F7D90[])(void*);
extern void (*D_800F7D9C[])(void*);
extern void (*D_800F7DA8[])(void*);
extern void (*D_800F7DB4[])(void*);

void func_800F3AD8(u8* self) {
    if (*(s32*)(self + 0x84) == 0 && self[0x70] == 0) {
        func_8002EE10(self);
    }
    self[3] = 0;
    switch ((s8)self[2]) {
    case 0:
    case 1:
        D_800F7D78[(s8)self[4]](self);
        break;
    case 2:
        D_800F7D84[(s8)self[4]](self);
        break;
    case 3:
        D_800F7D90[(s8)self[4]](self);
        break;
    case 4:
        D_800F7D9C[(s8)self[4]](self);
        break;
    case 5:
        D_800F7DA8[(s8)self[4]](self);
        break;
    case 6:
        D_800F7DB4[(s8)self[4]](self);
        break;
    }
}
