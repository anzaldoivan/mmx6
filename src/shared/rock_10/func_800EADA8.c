#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20 (*(s32**)0x1F800020)

extern void func_80016C48(s32, s32, void*);
extern void* func_8002C458();
extern u8 D_800FBCC0[][8];
extern s16 D_800FBD40[][3];
extern u16 D_800FCFEC;

void func_800EADA8(void* arg0, s8 arg1) {
    u8 idx;
    u8 b0;
    s32 h2;
    s32 h4;
    u16 ta;
    u16 te;
    s32 sa;
    s32 se;
    void* obj;
    void* spad;
    u16 count;

    idx = D_800FBCC0[M2C_FIELD(arg0, u8*, 0x88)][M2C_FIELD(arg0, u8*, 0x86)];
    if (idx != 0xFF) {
        b0 = *((u8*)D_800FBD40 + idx * 6);
        h2 = ((s16*)((u8*)D_800FBD40 + idx * 6))[1];
        h4 = ((s16*)((u8*)D_800FBD40 + idx * 6))[2];
        if (b0 != 0xFF) {
            obj = func_8002C458();
            if (obj != 0) {
                ((s32(*)(s32, s32, void*))func_80016C48)(2, 0x12, obj);
                M2C_FIELD(obj, u8*, 0) = 0x41;
                M2C_FIELD(obj, u8*, 1) = 0xB;
                M2C_FIELD(obj, u8*, 2) = arg1;
                M2C_FIELD(obj, void**, 0x7C) = arg0;
                M2C_FIELD(obj, s32*, 0x84) = b0;
                M2C_FIELD(obj, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
                ta = M2C_FIELD(arg0, u16*, 0xA);
                sa = h2 + ta;
                M2C_FIELD(obj, s16*, 0xA) = sa;
                M2C_FIELD(obj, s16*, 0x8) = 0;
                te = M2C_FIELD(arg0, u16*, 0xE);
                se = h4 + te;
                M2C_FIELD(obj, s16*, 0xE) = se;
                M2C_FIELD(obj, s16*, 0xC) = 0;
                M2C_FIELD(obj, u16*, 0x42) =
                    M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
                M2C_FIELD(obj, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
                spad = SPAD20;
                M2C_FIELD(obj, void**, 0x3C) =
                    (u8*)spad + M2C_FIELD(spad, s32*, 0x40);
                M2C_FIELD(obj, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
                M2C_FIELD(obj, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
                count = D_800FCFEC;
                M2C_FIELD(obj, u16*, 0x90) = count;
                M2C_FIELD(arg0, u16*, 0x84) = count;
                D_800FCFEC = count + 1;
                M2C_FIELD(arg0, u8*, 0x89) = 1;
            }
        }
    }
}
