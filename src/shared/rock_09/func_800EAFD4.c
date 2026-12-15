// rolefeed (3.1 T4): func_800EAFD4 of src/rock_09/E9860.c
#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#undef g_Player
extern struct X4_PlayerObj g_Player;

void func_800E9970(s8* self, s8* parent);
void func_800E9A60(struct X4_VisualObj* arg0, struct X4_PlayerObj* arg1);

// clang-format on

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

s32 random_byte();
extern u8 D_800F4BF0[];

void func_800EAFD4(void* arg0) {
    s32 speed;
    u8* p;

    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        speed = 0x3C000;
        p = D_800F4BF0 + 0xFB0;
        M2C_FIELD(arg0, void**, 0x50) = p;
        p = 0;
        M2C_FIELD(arg0, void**, 0x54) = D_800F4BF0 + 0xFB4;
        M2C_FIELD(arg0, s32*, 0x24) = speed;
        do {
            M2C_FIELD(SPAD, s16*, 0x82) = random_byte() & 0x1F;
        } while (0);
        M2C_FIELD(arg0, u8*, 6) += 1;
    }
}
