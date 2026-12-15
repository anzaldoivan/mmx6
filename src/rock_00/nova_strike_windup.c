#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK apply_player_motion(void*);    /* extern */
M2C_UNK player_nova_strike_hit_wall(); /* extern */

void player_nova_strike_windup(void* arg0) {
    player_nova_strike_hit_wall();
    if (M2C_FIELD(arg0, s8*, 0x45) & 0x80) {
        M2C_FIELD(arg0, s8*, 0x45) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        return;
    }
    apply_player_motion(arg0);
}
