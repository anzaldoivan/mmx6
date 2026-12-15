#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_8002D2D4(); /* extern */
extern u8 D_800FCE24[];
extern u8 D_800FCEA4[];

s32 func_800F5D58(void* arg0) {
    extern u8 D_800CCF5C;
    u8* p = (u8*)arg0;
    u8* tbl;
    s32 c;

    M2C_FIELD(p, u8*, 6) = 0;
    if (M2C_FIELD(p, s8*, 0x8A) == 0 &&
        M2C_FIELD(p, s8*, 0x5C) <= (s8)D_800CCF5C / 2) {
        s32 r = func_8002D2D4() & 7;
        M2C_FIELD(p, u8*, 0x8B) = r;
        c = 0;
        M2C_FIELD(p, u8*, 0x8C) = c;
        M2C_FIELD(p, u8*, 0x8A) = 1;
        M2C_FIELD(p, u8*, 5) = D_800FCEA4[r * 8 + c];
        M2C_FIELD(p, u8*, 0x8C) = c + 1;
        return;
    }
    switch (M2C_FIELD(p, s8*, 0x8A)) {
    case 0:
        tbl = D_800FCE24;
        {
            u8 v = *(M2C_FIELD(p, s8*, 0x8C) + (M2C_FIELD(p, s8*, 0x8B) << 3) +
                     tbl);
            if (v == 0xFF) {
                s32 r = func_8002D2D4() & 0xF;
                M2C_FIELD(p, u8*, 0x8B) = r;
                M2C_FIELD(p, u8*, 0x8C) = 0;
                M2C_FIELD(p, u8*, 5) = tbl[r * 8];
            } else {
                M2C_FIELD(p, u8*, 5) = v;
            }
            M2C_FIELD(p, u8*, 0x8C)++;
            break;
        }
    case 1:
        tbl = D_800FCEA4;
        {
            u8 v = *(M2C_FIELD(p, s8*, 0x8C) + (M2C_FIELD(p, s8*, 0x8B) << 3) +
                     tbl);
            if (v == 0xFF) {
                s32 r = func_8002D2D4() & 0xF;
                M2C_FIELD(p, u8*, 0x8B) = r;
                M2C_FIELD(p, u8*, 0x8C) = 0;
                M2C_FIELD(p, u8*, 5) = tbl[r * 8];
            } else {
                M2C_FIELD(p, u8*, 5) = v;
            }
            M2C_FIELD(p, u8*, 0x8C)++;
            break;
        }
    case -1: {
        s32 r = func_8002D2D4() & 0xF;
        M2C_FIELD(p, u8*, 0x8B) = r;
        M2C_FIELD(p, u8*, 0x8C) = 0;
        M2C_FIELD(p, u8*, 5) = D_800FCE24[r * 8];
        M2C_FIELD(p, u8*, 0x8C) = 1;
        M2C_FIELD(p, u8*, 0x8A) = 0;
        break;
    }
    }
}
