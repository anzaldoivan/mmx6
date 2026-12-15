#include "common.h"
#include "mmx6/x4.h"

extern s16 D_800970AA;
extern s16 D_80097202;
extern u8 D_80100A58[][8];
extern u16 D_80100A68[][2];

void func_800FF9AC(struct X4_AnimatedObj*);

#define F(type, off) (*(type*)((u8*)arg0 + (off)))

void func_800FA744(struct X4_AnimatedObj* arg0) {
    s32 sw;
    s32 d;

    func_800FF9AC(arg0);
    sw = D_80100A58[F(s16, 0x7C)][arg0->unk7];
    switch (sw) {
    case 1:
        if ((F(u16, 0x7E) & 0xF) == 0) {
            F(u16, 0x84) = D_80100A68[sw][0];
        } else {
            F(u16, 0x86) = D_80100A68[sw][1];
            d = D_800970AA - (s16)D_80097202;
            if (d < 0x31) {
                F(u16, 0x84) = 0x30;
            } else if (d >= 0x90) {
                F(u16, 0x84) = 0x90;
            } else {
                F(u16, 0x84) = (D_800970AA - D_80097202) & 0xFF0;
            }
        }
        F(u16, 0x86) = D_80100A68[sw][1];
        break;
    case 4:
        if ((F(u16, 0x7E) & 0xF0) == 0) {
            F(u16, 0x84) = D_80100A68[sw][0];
        } else {
            F(u16, 0x86) = D_80100A68[sw][1];
            d = D_800970AA - (s16)D_80097202;
            if (d < 0xB1) {
                F(u16, 0x84) = 0xB0;
            } else if (d >= 0x110) {
                F(u16, 0x84) = 0x110;
            } else {
                F(u16, 0x84) = (D_800970AA - D_80097202) & 0xFF0;
            }
        }
        F(u16, 0x86) = D_80100A68[sw][1];
        break;
    case 0:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        F(u16, 0x84) = D_80100A68[sw][0];
        F(u16, 0x86) = D_80100A68[sw][1];
        break;
    }
    arg0->action_phase++;
}
