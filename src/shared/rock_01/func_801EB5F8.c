#include "common.h"

#define M2C_UNK s32

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*); /* extern */
M2C_UNK func_80017A04();                        /* extern */
s32 func_8003906C(void*);                       /* extern */
s32 func_80039984(void*);                       /* extern */
s32 func_8003A2CC(void*);                       /* extern */
s32 func_8003A488(void*);                       /* extern */
M2C_UNK func_8003B054(void*);                   /* extern */
M2C_UNK func_8003BA04(void*, M2C_UNK);          /* extern */
M2C_UNK func_8003BB94(void*, M2C_UNK, s8);      /* extern */
void func_8003D18C(void* arg0);                 /* extern */
void func_8003D394(void* arg0);                 /* extern */
s32 func_801EA34C(void*);                       /* extern */
s32 func_801ECCD4(void*);                       /* extern */
M2C_UNK func_801ECD54(void*, M2C_UNK);          /* extern */
M2C_UNK func_801ECD90(void*, M2C_UNK);          /* extern */
void func_801EB5F8(s8* p);                      /* extern */

#define U8(o) (((u8*)p)[o])

static inline s32 try_switch(s8* p) {
    if (p[2] == 0) {
        return 0;
    }
    if (p[0xD3] == 0) {
        if (func_801EA34C(p) != 0) {
            return 1;
        }
        if (func_801ECCD4(p) != 0) {
            if (p[0x86] == 6) {
                func_8003BA04(p, 0x60);
                func_80016C48(1, 7, p);
                p[5] = 0x36;
            } else {
                func_8003BA04(p, 0x5B);
                func_80016C48(1, 8, p);
                p[5] = 0x32;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    p[6] = 0;
    func_801EB5F8(p);
    return 1;
}

void func_801EB5F8(s8* p) {
    s8 saved;
    u8 f;

    if (func_80039984(p) != 0) {
        return;
    }
    if (U8(0x89) & 8) {
        p[0x67] = 0;
        p[0x84] = 0;
        p[0x86] = 0;
        p[0x8C] = 0;
        if (p[0x8E] != 0) {
            if (p[5] == 0x32 && !((f = U8(0x45)) & 0x40)) {
                s8 keep = p[0x44];
                func_8003BB94(p, 0x5C, f & 0x1F);
                f = U8(0x45);
                p[0x44] = keep;
                if (f & 0x1F) {
                    U8(0x45) = f & 0x7F;
                    func_801ECD90(p, 0x1C);
                }
                p[5] = 0x30;
                p[6] = 1;
                return;
            }
            p[0x8E] = 0;
        }
        func_8003B054(p);
        return;
    }
    if (p[6] == 0) {
        U8(6)++;
    } else {
        func_80017A04(p);
        if (p[5] == 0x36) {
            func_801ECD54(p, 0x1D);
        }
        if (p[5] == 0x32) {
            func_801ECD54(p, 0x1B);
        }
    }
    if (p[0x8E] != 0 && p[0x46] == 0) {
        p[0x8E] = 0;
    }
    if (try_switch(p) != 0) {
        return;
    }
    saved = p[0x8E];
    p[0x8E] = 0;
    if (U8(0x45) & 0x40) {
        if (try_switch(p) != 0) {
            return;
        }
    }
    if (func_8003A488(p) != 0) {
        return;
    }
    if (func_8003A2CC(p) != 0) {
        return;
    }
    if (func_8003906C(p) != 0) {
        return;
    }
    p[0x8E] = saved;
    func_8003D18C(p);
    func_8003D394(p);
    if (p[0x8E] == 0) {
        ((void (*)(void*, s32, s8))func_8003BB94)(p, 0xB, 5);
        p[5] = 7;
        p[6] = 0;
    }
}

#undef U8
