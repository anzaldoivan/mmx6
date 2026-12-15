// rolefeed (3.1 T4): func_800F15E8 of src/rock_08/E9860.c

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
extern s16 D_800970AA;
extern s16 D_800F6AFA;

void func_800F15E8(void* arg0) {
    s32 angle;
    s32 t;

    switch (M2C_FIELD(arg0, s8*, 0x2)) {
    case 1: {
        s32 x = D_800F6AFA;
        s32 e = M2C_FIELD(arg0, s16*, 0xE) - 0x52B;
        angle = ratan2(x - e, D_800970AA - M2C_FIELD(arg0, s16*, 0xA));
    } break;
    case 2: {
        s32 x = D_800F6AFA;
        s32 e = M2C_FIELD(arg0, s16*, 0xE) - 0x51B;
        angle = ratan2(x - e, D_800970AA - M2C_FIELD(arg0, s16*, 0xA));
    } break;
    case 3: {
        s32 x = D_800F6AFA;
        s32 e = M2C_FIELD(arg0, s16*, 0xE) - 0x50B;
        angle = ratan2(x - e, D_800970AA - M2C_FIELD(arg0, s16*, 0xA));
    } break;
    case 4: {
        s32 x = D_800F6AFA;
        s32 e = M2C_FIELD(arg0, s16*, 0xE) - 0x4FB;
        angle = ratan2(x - e, D_800970AA - M2C_FIELD(arg0, s16*, 0xA));
    } break;
    }
    t = rcos(angle) * 16;
    M2C_FIELD(arg0, s32*, 0x20) = t * 3;
    t = -rsin(angle) * 16;
    M2C_FIELD(arg0, s32*, 0x24) = t * 3;
    play_sound(2, 0x35, arg0);
    M2C_FIELD(arg0, u8*, 0x6) += 1;
}
