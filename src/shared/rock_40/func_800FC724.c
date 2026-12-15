// rolefeed (3.1 T4): func_800FC724 of src/rock_40/FA000.c
// clang-format off

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
s32 random_byte();
extern M2C_UNK D_800FF804;
extern M2C_UNK D_800FF808;

void func_800FC724(u8* self) {
    u32 r;

    if (*(s8*)(self + 0x45) == 1) {
        ((void (*)(void*, s32, s8))set_animation_frame)(self, 0x13,
                                                        random_byte() & 3);
        {
            void* a = &D_800FF804;
            void* b = &D_800FF808;
            *(void**)(self + 0x50) = a;
            *(void**)(self + 0x54) = b;
        }
        r = random_byte();
        *(u16*)(self + 0x7E) = 8;
        self[5]++;
        *(u16*)(self + 0x7C) = (u8)(r % 70) + 20;
    }
}
