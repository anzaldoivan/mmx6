// rolefeed (3.1 T4): func_800F6998 of src/rock_11/F0F30.c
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
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
s32 set_animation();
s32 random_byte();
void func_800FA150(void*, u8);
void func_800FA234(void*, s32);
extern struct X4_PlayerObj g_Player;
extern struct X4_EngineObj g_playthrough_state;
extern s8 D_800FD2EC[];
extern u8 D_800FDA78[];
extern u16 D_800FDA7C;
#define D_800FDA7C_S16 (*(s16*)&D_800FDA7C)

void func_800F6998(void* arg0) {
    s32 i;
    s8 idx;

    play_sound(2, 0x21, arg0);
    set_animation(arg0, 8);
    {
        // !FAKE: depin: dropping it breaks the match (110/113)
        register s32 six asm("$2") = 6;
        M2C_FIELD(arg0, s8*, 0x60) = six;
    }
    M2C_FIELD(arg0, u8*, 0x8B) = 0;
    if (D_800FDA78[0] == 0 || D_800FDA78[1] == 0 || D_800FDA78[2] == 0) {
        idx = (u32)random_byte() % 3;
        for (i = 0; i < 3; i++) {
            if (D_800FDA78[idx] == 1) {
                idx++;
                if (idx >= 3) {
                    idx = 0;
                }
            }
        }
        func_800FA234(arg0, (u8)(idx + 0x20));
    }
    if (D_800FDA7C_S16 <
        D_800FD2EC[(u8)g_playthrough_state.player_initial_data[0x46]]) {
        func_800FA150(arg0, 1);
    }
    if (M2C_FIELD(arg0, s16*, 0xA) < g_Player.x_pos.i.hi) {
        M2C_FIELD(arg0, u8*, 0x15) = 0x40;
        M2C_FIELD(arg0, s32*, 0x20) = 0xFFFB0000;
        M2C_FIELD(arg0, s32*, 0x28) = -0x4000;
    } else {
        M2C_FIELD(arg0, u8*, 0x15) = 0;
        M2C_FIELD(arg0, s32*, 0x20) = 0x50000;
        M2C_FIELD(arg0, s32*, 0x28) = -0x4000;
    }
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x6) += 1;
}
