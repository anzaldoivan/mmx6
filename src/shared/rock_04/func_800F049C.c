// rolefeed (3.1 T4): func_800F049C of src/rock_04/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;
extern s32 D_800F6724;
extern s32 D_800F6728;
extern s32 D_800F6A00;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
s32 func_80027BA0();
s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800F6DF4[];
extern void (*D_800F6DFC[])(void*);

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define SH(p, o) (*(s16*)((u8*)(p) + (o)))

void func_800F049C(void* arg0) {
    if (g_Player.x_pos.i.hi >= 0x12E1 && g_Player.y_pos.i.hi >= 0x4C1) {
        func_80027BA0(0, 0x1240, 0x420, D_800F6DF4);
        play_sound(5, 3, 0);
        ZeroObjectState(arg0);
        return;
    }
    if (SH(arg0, 0x14) != 0) {
        if (!(SH(arg0, 0x14) & 1)) {
            background_objects[0].y_pos.i.hi += 3;
        } else {
            background_objects[0].y_pos.i.hi -= 3;
        }
        SH(arg0, 0x14)--;
    }
    D_800F6DFC[SB(arg0, 4)](arg0);
}
