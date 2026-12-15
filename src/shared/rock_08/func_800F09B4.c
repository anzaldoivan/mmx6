// rolefeed (3.1 T4): func_800F09B4 of src/rock_08/E9860.c

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
extern s16 D_800F6AF0;
extern s16 D_800F6AF8;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
void animate_object();
M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
s32 random_byte();
extern struct X4_EngineObj g_playthrough_state;

void func_800F09B4(void* arg0) {
    struct X4_EngineObj* e;
    u8 t;

    if (D_800F6AF0 == 0) {
        play_sound(2, 0x34, arg0);
        play_sound(2, 0x22, arg0);
        D_800F6AF0 = (random_byte() & 3) | 0x28;
    } else {
        D_800F6AF0 = D_800F6AF0 - 1;
    }
    animate_object(arg0);
    ((void (*)(void*))move_object)(arg0);
    if (M2C_FIELD(arg0, s16*, 0xA) < D_800F6AF8 + 0x760) {
        t = M2C_FIELD(arg0, u8*, 0x47);
        if (t == 4) {
            return;
        }
        if (t != 5) {
            e = &g_playthrough_state;
            if (M2C_FIELD(e, s8*, 0xC) != 0xC) {
                ((void (*)(s32, s32, s32))open_text_box)(
                    0, 0xFF, M2C_FIELD(e, u8*, 0x2E));
                M2C_FIELD(e, u8*, 0x2E) = 1;
            }
            ((void (*)(void*, s32))set_animation)(arg0, 0);
            M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
        }
    }
}
