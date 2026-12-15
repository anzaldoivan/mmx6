#include "common.h"
#include "mmx6/x4.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F9E04(struct X4_AnimatedObj*);
extern s16 D_800970AA;
extern s16 D_80097202;
extern u8 D_800FCCE4[][8];
extern u16 D_800FCCF4[][2];

void func_800F4B9C(void* arg0) {
    u8 c;
    u16 v;

    func_800F9E04(arg0);
    c = D_800FCCE4[M2C_FIELD(arg0, s16*, 0x7C)][M2C_FIELD(arg0, s8*, 7)];
    switch (c) {
    case 1:
        if (!(M2C_FIELD(arg0, u16*, 0x7E) & 0xF)) {
            M2C_FIELD(arg0, u16*, 0x84) = D_800FCCF4[c][0];
        } else {
            M2C_FIELD(arg0, u16*, 0x86) = D_800FCCF4[c][1];
            if (D_800970AA - D_80097202 < 0x31) {
                v = 0x30;
            } else if (D_800970AA - D_80097202 >= 0x90) {
                v = 0x90;
            } else {
                v = (D_800970AA - D_80097202) & 0xFF0;
            }
            M2C_FIELD(arg0, u16*, 0x84) = v;
        }
        M2C_FIELD(arg0, u16*, 0x86) = D_800FCCF4[c][1];
        break;
    case 4:
        if (!(M2C_FIELD(arg0, u16*, 0x7E) & 0xF0)) {
            M2C_FIELD(arg0, u16*, 0x84) = D_800FCCF4[c][0];
        } else {
            M2C_FIELD(arg0, u16*, 0x86) = D_800FCCF4[c][1];
            if (D_800970AA - D_80097202 < 0xB1) {
                v = 0xB0;
            } else if (D_800970AA - D_80097202 >= 0x110) {
                v = 0x110;
            } else {
                v = (D_800970AA - D_80097202) & 0xFF0;
            }
            M2C_FIELD(arg0, u16*, 0x84) = v;
        }
        M2C_FIELD(arg0, u16*, 0x86) = D_800FCCF4[c][1];
        break;
    case 0:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        M2C_FIELD(arg0, u16*, 0x84) = D_800FCCF4[c][0];
        M2C_FIELD(arg0, u16*, 0x86) = D_800FCCF4[c][1];
        break;
    }
    M2C_FIELD(arg0, u8*, 6)++;
}
