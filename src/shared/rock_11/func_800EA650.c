// rolefeed (3.1 T4): func_800EA650 of src/rock_11/E9860.c
// clang-format off

#include "common.h"
extern u8 D_800FB26C[];
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

void move_object();
void func_800EAB04(void*);
extern s16 D_80097202;

void func_800EA650(void* self) {
#define D_80097202 (*(s16*)&D_80097202)
    ((void (**)(void*))(D_800FB26C + 0xB7C))[M2C_FIELD(self, s8*, 0x6)](self);
    move_object(self);
    {
        // !FAKE: depin: dropping it breaks the match (47/51)
        register u8* p asm("$2") = SPAD;
        if (p[0x88] == 0) {
            if ((M2C_FIELD(self, u8*, 0x15) == 0 &&
                 M2C_FIELD(self, s16*, 0xA) < D_80097202 + 0xA0) ||
                (M2C_FIELD(self, u8*, 0x15) == 0x40 &&
                 D_80097202 + 0xA0 < M2C_FIELD(self, s16*, 0xA))) {
                SPAD[0x88] = 1;
                func_800EAB04(self);
            }
        }
    }
#undef D_80097202
}
