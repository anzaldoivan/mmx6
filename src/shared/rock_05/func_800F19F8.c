// rolefeed (3.1 T4): func_800F19F8 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_4C (*(u8**)0x1F80004C)

s32 play_sound();
void animate_object();
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800F4484;

void func_800F19F8(u8* arg0) {
    s32 t;
    s32 k;

    ((void (*)())animate_object)();
    {
        u8* p = SCRATCH_4C;
        t = p[0x8B];
    }
    k = 2;
    if (t == k) {
        background_objects[1].y_pos.u.hi -= 2;
        if ((s16)background_objects[1].y_pos.u.hi > D_800F4484 + 0xB30) {
            return;
        }
        play_sound(2, 3, arg0);
        arg0[5] = 7;
        arg0[6] = 0;
    } else if (t == 1) {
        background_objects[1].y_pos.u.hi += 2;
        if ((s16)background_objects[1].y_pos.u.hi >= D_800F4484 + 0x990) {
            play_sound(2, 3, arg0);
            arg0[5] = 7;
            arg0[6] = 0;
        }
    }
}
