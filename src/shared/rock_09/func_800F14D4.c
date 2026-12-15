#include "common.h"
#include "mmx6/x4.h"

s32 func_800179A4(void*, s32);
s32 func_8002A47C(s32);
extern u16 D_800CCEDC;
extern void* D_800F6C08;

#define OWNER_UNK1 (((struct X4_MainObj*)D_800F6C08)->id)
#define STAGE (*(s8*)&D_800CCEDC)
#define SPAD20 (*(s32*)0x1F800020)
#define SPAD9C (*(s32*)0x1F80009C)

void func_800F14D4(void* self, s32 arg1) {
    struct X4_MainObj* arg0 = self;

    if ((u32)arg1 < 0x1C) {
        arg0->unk40 = 0x140;
        arg0->unk42 = ((func_8002A47C(OWNER_UNK1) * 4 + 0x20) % 16) |
                      (((func_8002A47C(OWNER_UNK1) + 8) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20 + ((s32*)SPAD20)[func_8002A47C(OWNER_UNK1)]);
        if (STAGE == 0xC) {
            arg0->unk42 = 0x7948;
            arg0->sprite_frames = (const u8*)(SPAD9C + ((s32*)SPAD9C)[0]);
        }
    } else if ((u32)arg1 < 0x21) {
        arg0->unk40 = 0x140;
        arg0->unk42 = ((func_8002A47C(OWNER_UNK1) * 4 + 0x20) % 16) |
                      (((func_8002A47C(OWNER_UNK1) + 8) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20 + ((s32*)SPAD20)[func_8002A47C(OWNER_UNK1) + 1]);
        if (STAGE == 0xC) {
            arg0->unk42 = 0x7948;
            arg0->sprite_frames = (const u8*)(SPAD9C + ((s32*)SPAD9C)[1]);
        }
    } else {
        arg0->unk40 = 0x540;
        arg0->unk42 = (((func_8002A47C(OWNER_UNK1) + 1) * 4 + 0x20) % 16) |
                      (((func_8002A47C(OWNER_UNK1) + 1 + 8) / 4 + 0x1E0) << 6);
        arg0->sprite_frames =
            (const u8*)(SPAD20 + ((s32*)SPAD20)[func_8002A47C(OWNER_UNK1) + 2]);
        if (STAGE == 0xC) {
            arg0->unk42 = 0x794C;
            arg0->sprite_frames = (const u8*)(SPAD9C + ((s32*)SPAD9C)[2]);
        }
    }
    ((void (*)(void*, s32))func_800179A4)(arg0, arg1);
}

#undef OWNER_UNK1
#undef STAGE
#undef SPAD20
#undef SPAD9C
