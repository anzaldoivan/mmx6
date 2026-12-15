#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);
extern void (*D_800F76CC[])(void*);
extern void (*D_800F76D8[])(void*);
extern void (*D_800F76E4[])(void*);
extern void (*D_800F76F0[])(void*);
extern void (*D_800F76FC[])(void*);
extern void (*D_800F7708[])(void*);
extern void (*D_800F7714[])(void*);
extern void (*D_800F7720[])(void*);
extern void (*D_800F772C[])(void*);
extern void (*D_800F7738[])(void*);
extern void (*D_800F7744[])(void*);
extern void (*func_800F7750[])(void*);

#define B(p, o) (*(s8*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))

void func_800F0A24(void* arg0) {
    if (W(arg0, 0x84) == 0 && UB(arg0, 0x70) == 0) {
        func_8002EE10(arg0);
    }
    B(arg0, 3) = 0;
    switch (B(arg0, 2)) {
    case 0:
        D_800F76CC[B(arg0, 4)](arg0);
        break;
    case 1:
        D_800F76D8[B(arg0, 4)](arg0);
        break;
    case 2:
        D_800F76E4[B(arg0, 4)](arg0);
        break;
    case 3:
        D_800F76F0[B(arg0, 4)](arg0);
        break;
    case 4:
        D_800F76FC[B(arg0, 4)](arg0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        D_800F7708[B(arg0, 4)](arg0);
        break;
    case 11:
        D_800F7714[B(arg0, 4)](arg0);
        break;
    case 12:
        D_800F7720[B(arg0, 4)](arg0);
        break;
    case 13:
        D_800F772C[B(arg0, 4)](arg0);
        break;
    case 14:
        D_800F7738[B(arg0, 4)](arg0);
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        D_800F7744[B(arg0, 4)](arg0);
        break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        func_800F7750[B(arg0, 4)](arg0);
        break;
    }
}
