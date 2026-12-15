// rolefeed (3.1 T4): func_800F95C4 of src/rock_11/F0F30.c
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

s32 set_animation();
s32 random_byte();
void func_800FA150(void*, u8);
extern s16 D_800970AA;
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800E9B8C[];
extern s8 D_800FD2EC[];
extern u16 D_800FDA7C;
#define D_800FDA7C_S16 (*(s16*)&D_800FDA7C)

void func_800F95C4(void* arg0) {
    s8 buf[4];
    s8 t;

    __builtin_memcpy(buf, D_800E9B8C, 4);
    set_animation(arg0, 8);
    if (D_800FDA7C_S16 <
        (t = D_800FD2EC[(u8)g_playthrough_state.player_initial_data[0x46]])) {
        if ((random_byte() & 0xF) >=
            buf[(u8)g_playthrough_state.player_initial_data[0x46]]) {
            func_800FA150(arg0, 1);
        }
    }
    if (*(s16*)((u8*)arg0 + 0xA) < D_800970AA) {
        *((u8*)arg0 + 0x15) = 0x40;
        *(s32*)((u8*)arg0 + 0x20) = 0xFFFB0000;
        *(s32*)((u8*)arg0 + 0x28) = -0x4000;
    } else {
        *((u8*)arg0 + 0x15) = 0;
        *(s32*)((u8*)arg0 + 0x20) = 0x50000;
        *(s32*)((u8*)arg0 + 0x28) = -0x4000;
    }
    *(s32*)((u8*)arg0 + 0x24) = 0;
    *(s32*)((u8*)arg0 + 0x2C) = 0;
    *((u8*)arg0 + 6) += 1;
}
