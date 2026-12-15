#include "common.h"

void* alloc_sprite_slot();

void func_800EFBFC(void* arg0, u8 arg1, s16 arg2, s16 arg3) {
    u8* temp_v0;

    temp_v0 = alloc_sprite_slot();
    if (temp_v0 != 0) {
        temp_v0[0] = 1;
        temp_v0[1] = 0x2D;
        temp_v0[0x54] = *(u8*)((u8*)arg0 + 0x54);
        temp_v0[2] = arg1;
        *(s16*)(temp_v0 + 0xA) = arg2;
        *(s16*)(temp_v0 + 0xE) = arg3;
    }
}
