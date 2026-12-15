#include "common.h"
#define M2C_UNK s32

M2C_UNK func_80017A04();
M2C_UNK func_80030ECC(void*);
s32 func_80031474(void*);
M2C_UNK func_80049E50(void*);
void func_800F9DD0(void* arg0);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_8007569C;
extern void (*D_800FD344[])(void*);
extern u16 D_800FDA7C;

#define F_S8(p, o) (*(s8*)((u8*)(p) + (o)))
#define F_U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F_S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F_U16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F_PTR(p, o) (*(void**)((u8*)(p) + (o)))

void func_800F610C(u8* arg0) {
    s32 r;

    if (F_S8(F_PTR(arg0, 0x80), 4) != 1) {
        F_U8(arg0, 4) = 6;
        F_U8(arg0, 3) = 0;
        return;
    }
    func_80017A04(arg0);
    (*(void (**)(void*))((u8*)D_800FD344 + (F_S8(arg0, 5) << 2)))(arg0);
    func_800F9DD0(arg0);
    r = func_80031474(arg0);
    if (r < 0) {
        func_80049E50(arg0);
        F_U8(arg0, 4) = 6;
        F_U8(arg0, 3) = 0;
        return;
    }
    if (r > 0 && r != 0x7F) {
        F_PTR(arg0, 0x58) = &D_8007433C;
        F_S16(arg0, 0x84) = 0x14;
        switch (r) {
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 38:
        case 40:
        case 51:
        case 52:
            if ((s16)D_800FDA7C >= 2) {
                if (++F_S8(arg0, 0x8D) == 4) {
                    func_80049E50(arg0);
                    F_U8(arg0, 4) = 6;
                    F_U8(arg0, 3) = 0;
                    return;
                }
            }
            break;
        }
    }
    if (F_S16(arg0, 0x84) != 0) {
        if (F_S16(arg0, 0x84)-- & 2) {
            F_U16(arg0, 0x42) |= 0x8000;
        } else {
            F_U16(arg0, 0x42) &= 0x7FFF;
        }
        if (F_S16(arg0, 0x84) == 0) {
            F_PTR(arg0, 0x58) = &D_8007569C;
            F_U16(arg0, 0x42) &= 0x7FFF;
        }
    }
    func_80030ECC(arg0);
}
