// rolefeed (3.1 T4): func_800EDF3C of src/rock_04/E9860.c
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
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_80027BA0();
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern s32 g_class4_slots[];
extern u8 D_800F6C40[];

void func_800EDF3C(void* arg0) {
    u32 i;
    s8 z;

    if (g_Player.x_pos.i.hi >= 0x1741 && g_Player.y_pos.i.hi < 0x4DC) {
        M2C_FIELD(arg0, s8*, 5) = 0;
        M2C_FIELD(arg0, s16*, 0x18) = 0;
        M2C_FIELD(arg0, s8*, 0x1A) = 0;
        M2C_FIELD(arg0, u8*, 4)++;
        func_80027BA0(0, 0x1740, 0x4F0, D_800F6C40);
        z = 0;
        background_objects[0].unk4C = 1;
        background_objects[0].unk28 = 0x430;
        background_objects[0].unk2A = 0x140;
        for (i = 0; i < 0x50; i++) {
            s8* p = (s8*)&g_class4_slots[i * 41];
            if (p[1] == 7) {
                s8* q = p;
                s32 n = 0xA3;
                do {
                    *q++ = z;
                } while (n-- != 0);
            }
        }
    }
}
