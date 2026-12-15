#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32

M2C_UNK func_800179A4(void*, M2C_UNK);     /* extern */
M2C_UNK func_800179D0(void*, M2C_UNK, s8); /* extern */
#define func_800179D0 ((void (*)(void*, s32, s8))func_800179D0)
struct X4_VisualObj* func_8002C398(void); /* extern */
void func_8003CF24(s32, s32, s32);        /* extern */
extern s32 D_8007798C;
extern s32 D_8009718C;
extern struct X4_EngineObj D_800CCED0;
extern u8 D_801EE68C[][4];

#define SCRATCH_1C (*(u8**)0x1F80001C)
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define H(p, o) (*(s16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define ENG_5F D_800CCED0.unk5F

void func_801ED3DC(u8* arg0, u8* arg1) {
    u8* v;
    s32 s2;
    s32 a1;
    s32 idx;

    B(arg0, 3) = 1;
    if (D_801EE68C[SB(arg0, 1) - 0x18][2] != 0 && (D_8009718C & 0x800000) &&
        SB(arg1, 5) != 0x37) {
        v = (u8*)func_8002C398();
        if (v != 0) {
            B(v, 0) = 0x21;
            B(v, 1) = 3;
            B(v, 2) = 0x10;
            B(v, 0x14) = B(arg1, 0x14);
            W(v, 0x3C) = (s32)(SCRATCH_1C + W(SCRATCH_1C, 0x2C));
            W(v, 0x30) = (s32)&D_8007798C;
            H(v, 0x40) = 0;
            H(v, 0x42) = 0x7802;
            B(v, 0x16) = 0;
            W(v, 8) = W(arg1, 8);
            W(v, 0xC) = W(arg1, 0xC);
            B(v, 0x15) = B(arg1, 0x15);
            B(v, 0x5C) = B(arg1, 0x17);
            B(v, 0x5D) = B(arg0, 1);
        }
    }
    H(arg0, 0x40) = H(arg1, 0x40);
    W(arg0, 0x3C) = W(arg1, 0x3C);
    W(arg0, 0x30) = W(arg1, 0x30);
    H(arg0, 0x42) = 0x7801;
    B(arg0, 0x16) = 2;
    if (SB(arg0, 1) == 0x2A) {
        B(arg0, 2) = B(arg1, 0xCB);
    }
    idx = SB(arg0, 1) - 0x18;
    s2 = D_801EE68C[idx][1];
    a1 = D_801EE68C[idx][0];
    if (s2 == 3) {
        if (ENG_5F & 0x20) {
            s2 = 4;
        } else if (W(arg1, 0xEC) & 0x1000000) {
            s2 = 5;
        } else if (W(arg1, 0xEC) & 0x400000) {
            s2 = 4;
        }
        if (SB(arg1, 2) != 0) {
            if ((W(arg1, 0xEC) & 0x1000000) || (ENG_5F & 0x20)) {
                B(arg0, 0x9C) = D_801EE68C[SB(arg0, 1) - 0x18][5];
            }
        }
    }
    if (SB(arg0, 1) == 0x1C) {
        func_800179D0(arg0, 0x74, B(arg1, 0x45) & 0x1F);
        B(arg0, 0x44) = B(arg1, 0x44);
    } else {
        func_800179A4(arg0, a1);
    }
    if (SB(arg0, 1) == 0x1A && SB(arg1, 5) == 0x37) {
        s2 = 8;
    }
    func_8003CF24(s2, 1, 1);
    if (SB(arg0, 1) == 0x24 && SB(arg0, 2) != 0) {
        func_800179A4(arg0, 0x7C);
    }
    if ((u8)(B(arg0, 1) - 0x23) < 2) {
        W(arg0, 0x8C) = 0;
        W(arg0, 0x90) = 0;
        B(arg0, 0x64) = 0;
    } else {
        B(arg0, 0x64) = B(arg0, 0x45);
    }
    B(arg0, 4)++;
}
#undef func_800179D0
