// rolefeed (3.1 T4): func_800F8894 of src/rock_11/F0F30.c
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
#define M2C_UNK s32

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800F9E00(u8* arg0, u8 arg1);
extern s8 D_800CCF5C;

void func_800F8894(u8* arg0) {
    s8 state = *(s8*)(arg0 + 0x45);

    if (state == 1) {
        if (random_byte() & 1) {
            play_sound(2, 0x22, arg0);
        } else {
            play_sound(2, 0x23, arg0);
        }
        if (D_800CCF5C / 2 >= *(s8*)(arg0 + 0x5C)) {
            func_800F9E00(arg0, 1);
        } else {
            func_800F9E00(arg0, 0);
        }
    } else if (state == 2) {
        ((void (*)(u8*, s32))set_animation)(arg0, 1);
        {
            u32 r;

            *(s16*)(arg0 + 0x7E) = 0x5A;
            r = random_byte();
            arg0[6]--;
            *(u8*)(arg0 + 0x89) = r % 24 + 8;
        }
    }
}
