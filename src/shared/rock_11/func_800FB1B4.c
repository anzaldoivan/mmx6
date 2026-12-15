// rolefeed (3.1 T4): func_800FB1B4 of src/rock_11/F0F30.c
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
s32 is_text_box_seen(M2C_UNK);
M2C_UNK set_text_box_seen(M2C_UNK);

#define F(type, off) M2C_FIELD(self, type*, off)

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_BackgroundObj background_objects[3];

void func_800FB1B4(u8* arg0) {
    s32 one = 1;

    *(s16*)(arg0 + 0x16) = one;
    *(s8*)(arg0 + 0x15) += arg0[0x16];
    if (*(s8*)(arg0 + 0x15) >= 0) {
        if (*(s8*)(arg0 + 0x15) < 0x10) {
            return;
        }
        if (++*(s8*)(arg0 + 0x14) >= 3) {
            *(s8*)(arg0 + 0x14) = 0;
        }
    } else {
        if (*(s8*)(arg0 + 0x15) >= -0xF) {
            return;
        }
        if (--*(s8*)(arg0 + 0x14) < 0) {
            *(s8*)(arg0 + 0x14) = 2;
        }
    }
    {
        s32 t = *(s8*)(arg0 + 0x14);
        background_objects[2].unk4C = one;
        background_objects[2].y_pos.u.hi = t << 8;
    }
    *(s8*)(arg0 + 0x15) = 0;
}
