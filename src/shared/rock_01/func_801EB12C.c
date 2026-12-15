#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*); /* extern */
s32 func_8002D2D4();                            /* extern */
M2C_UNK func_8003BA04(void*, M2C_UNK);          /* extern */
M2C_UNK func_8003CFE0(void*, M2C_UNK);          /* extern */
M2C_UNK func_801ECD90(void*, M2C_UNK);          /* extern */
extern u8 D_801EE3BC[];

s32 func_801EB12C(void* arg0) {
    s32 next;
    s32 bit;

    if (M2C_FIELD(arg0, s8*, 0xD3) != 0) {
        return 0;
    }
    if (!(M2C_FIELD(arg0, u8*, 0x45) & 0x30)) {
        return 0;
    }
    if ((M2C_FIELD(arg0, u16*, 0x80) & 0x10) &&
        (M2C_FIELD(arg0, u8*, 0x45) & 0x20)) {
        next = M2C_FIELD(arg0, u8*, 0xCB) + 1;
        M2C_FIELD(arg0, u8*, 0xCB) = next;
        func_8003BA04(arg0, (s8)next + 0x58);
        func_80016C48(1, D_801EE3BC[M2C_FIELD(arg0, s8*, 0xCB) * 2], arg0);
        if (M2C_FIELD(arg0, s8*, 0xCB) >= 2) {
            func_8003CFE0(arg0,
                          (D_801EE3BC + M2C_FIELD(arg0, s8*, 0xCB) * 2)[1]);
        } else if (func_8002D2D4() & 4) {
            func_8003CFE0(arg0,
                          (D_801EE3BC + M2C_FIELD(arg0, s8*, 0xCB) * 2)[1]);
        }
        func_801ECD90(arg0, (s8)(M2C_FIELD(arg0, u8*, 0xCB) + 0x18));
        return 1;
    }
    if (M2C_FIELD(arg0, u8*, 0x45) & 0x10) {
        if (M2C_FIELD(arg0, s8*, 6) == 1) {
            bit = M2C_FIELD(arg0, u8*, 0x15) & 0x40;
            if ((bit == 0 && (M2C_FIELD(arg0, u16*, 0x7C) & 1)) ||
                ((u8)bit != 0 && (M2C_FIELD(arg0, u16*, 0x7C) & 2))) {
                M2C_FIELD(arg0, s8*, 6) = 2;
                bit = M2C_FIELD(arg0, u8*, 0x15) ^ 0x40;
                next = M2C_FIELD(arg0, u8*, 0xCB) + 1;
                M2C_FIELD(arg0, u8*, 0xCB) = next;
                M2C_FIELD(arg0, u8*, 0x15) = bit;
                if ((s8)next >= 2) {
                    M2C_FIELD(arg0, u8*, 0xCB) = 1;
                }
                func_8003BA04(arg0, M2C_FIELD(arg0, s8*, 0xCB) + 0x58);
                func_80016C48(1, D_801EE3BC[M2C_FIELD(arg0, s8*, 0xCB) * 2],
                              arg0);
                if (func_8002D2D4() & 4) {
                    func_8003CFE0(
                        arg0, (D_801EE3BC + M2C_FIELD(arg0, s8*, 0xCB) * 2)[1]);
                }
                func_801ECD90(arg0, (s8)(M2C_FIELD(arg0, u8*, 0xCB) + 0x18));
                return 1;
            }
        }
    }
    return 0;
}
