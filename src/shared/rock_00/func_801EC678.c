#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 player_nova_strike_hit_wall(void* arg0) {
    s32 mask;

    if (M2C_FIELD(arg0, u8*, 0x89) & 4) {
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
    }
    mask = 2;
    if (M2C_FIELD(arg0, u8*, 0x15) != 0) {
        mask = 1;
    }
    if (M2C_FIELD(arg0, u8*, 0x89) & mask) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        return 1;
    }
    return 0;
}
