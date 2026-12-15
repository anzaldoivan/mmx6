#include "common.h"
#include "mmx6/rock_11.h"

#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif

s32 random_byte();

s32 func_800F0050(void* self) {
    s8 area;
    s32 row;
    s32 off;
    u8* tb;

    area = M2C_FIELD(self, s8*, 0x87);
    M2C_FIELD(self, u8*, 0x6) = 0;
    if (area != D_800FD514) {
        M2C_FIELD(self, s8*, 0x87) = D_800FD514;
        M2C_FIELD(self, s8*, 0x85) = random_byte() & 0xF;
        M2C_FIELD(self, s8*, 0x86) = 0;
        M2C_FIELD(self, u8*, 0x5) =
            (D_800FB26C + 0xE44)[M2C_FIELD(self, s8*, 0x87) * 128 +
                                 M2C_FIELD(self, s8*, 0x85) * 8];
    } else {
        row = area * 128;
        tb = D_800FB26C + 0xE44;
        off = M2C_FIELD(self, s8*, 0x85) * 8;
        if (tb[M2C_FIELD(self, s8*, 0x86) + off + row] == 0xFF) {
            M2C_FIELD(self, s8*, 0x87) = D_800FD514;
            M2C_FIELD(self, s8*, 0x85) = random_byte() & 0xF;
            M2C_FIELD(self, s8*, 0x86) = 0;
            M2C_FIELD(self, u8*, 0x5) = tb[M2C_FIELD(self, s8*, 0x87) * 128 +
                                           M2C_FIELD(self, s8*, 0x85) * 8];
        } else {
            M2C_FIELD(self, u8*, 0x5) =
                tb[M2C_FIELD(self, s8*, 0x86) + off + row];
        }
    }
    M2C_FIELD(self, s8*, 0x86)++;
}
