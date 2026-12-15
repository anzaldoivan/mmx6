// rolefeed (3.1 T4): func_800F4F24 of src/rock_04/E9860.c

#include "common.h"

s32 random_byte();
extern u8 D_800F6FB0[];
extern u8 D_800F7030[];

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))

void func_800F4F24(void* arg0) {
    s8 kind;
    s8 r;

    if (--H(arg0, 0x7C) == 0) {
        H(arg0, 0x88) = 0x28;
        UB(arg0, 6) = 0;
        r = random_byte() & 0xF;
        kind = SB(arg0, 0x8A);
        UB(arg0, 0x8B) = r;
        UB(arg0, 0x8C) = 0;
        switch (kind) {
        case -1:
        case 0:
            UB(arg0, 5) = D_800F6FB0[r * 8];
            break;
        case 1:
            UB(arg0, 5) = D_800F7030[r * 8];
            break;
        }
        UB(arg0, 0x8C)++;
    }
}
