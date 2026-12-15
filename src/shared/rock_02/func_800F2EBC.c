// rolefeed (3.1 T4): func_800F2EBC of src/rock_02/E9860.c
#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK stop_sound(M2C_UNK, M2C_UNK);
s32 set_animation();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern M2C_UNK D_8007433C;
extern M2C_UNK D_8007523C;
extern struct X4_PlayerObj g_Player;
extern void (*D_800FB850[])(void*);

#define SPAD (*(u8**)0x1F80004C)

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32*)0x1F800020)
#define SPAD4C (*(u8**)0x1F80004C)

M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_8002A47C(s32);
void* func_8002C458();
void move_object();
void func_800F82C0();
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

void func_800F2EBC(void* arg0) {
    void* p;
    s16 x;
    s16 y;

    move_object((s32)arg0);
    x = M2C_FIELD(arg0, s16*, 0xA);
    if ((background_objects[0].unk1E + 0x110 >= x &&
         background_objects[0].unk1E + 0xF0 < x &&
         (y = M2C_FIELD(arg0, s16*, 0xE),
          background_objects[0].unk22 + 0x70 >= y) &&
         background_objects[0].unk22 + 0x50 < y) ||
        SPAD4C[0x88] != 0) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        if (M2C_FIELD(arg0, s16*, 0x7C) == 0) {
            p = func_8002C458();
            if (p != 0) {
                M2C_FIELD(p, u8*, 0) = 0x41;
                M2C_FIELD(p, u8*, 1) = 0x15;
                M2C_FIELD(p, u8*, 2) = 3;
                M2C_FIELD(p, s32*, 8) = M2C_FIELD(arg0, s32*, 8);
                M2C_FIELD(p, s16*, 0xE) = background_objects[0].unk22 + 0xC0;
                M2C_FIELD(p, s16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
                M2C_FIELD(p, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
                M2C_FIELD(p, s32*, 0x3C) =
                    SPAD20 +
                    *(s32*)(func_8002A47C(M2C_FIELD(arg0, s8*, 1)) * 4 +
                            SPAD20 + 4);
                M2C_FIELD(p, s16*, 0x40) = M2C_FIELD(arg0, s16*, 0x40);
                M2C_FIELD(p, void**, 0x7C) = arg0;
            }
        }
        func_800F82C0(arg0);
        {
            void* e = &g_playthrough_state;
            M2C_FIELD(e, u8*, 0x24) = 0;
            M2C_FIELD(e, s32*, 0x20) = 0;
        }
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
        open_text_box(5, 0xFF, 0);
    }
}
