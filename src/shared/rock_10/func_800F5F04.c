#include "common.h"
#include "mmx6/x4.h"

s32 func_8002A47C(s32);
extern s8 D_800CCEDC;

#define SPAD20 (*(u8**)0x1F800020)
#define SPAD9C (*(u8**)0x1F80009C)

void func_800F5F04(void* self, s32 arg1) {
    struct X4_MainObj* arg0 = self;

    if ((u8)arg1 == 0) {
        arg0->unk40 = 0x140;
        if (D_800CCEDC == 0xC) {
            arg0->unk42 = 0x7948;
            arg0->sprite_frames = SPAD9C + ((s32*)SPAD9C)[0];
        } else {
            s32 a = func_8002A47C(arg0->id);

            arg0->unk42 = ((a * 4 + 0x20) % 16) |
                          (((func_8002A47C(arg0->id) + 8) / 4 + 0x1E0) << 6);
            arg0->sprite_frames =
                SPAD20 + ((s32*)SPAD20)[func_8002A47C(arg0->id)];
        }
    } else {
        arg0->unk40 = 0x540;
        if (D_800CCEDC == 0xC) {
            arg0->unk42 = 0x794C;
            arg0->sprite_frames = SPAD9C + ((s32*)SPAD9C)[1];
        } else {
            s32 a = func_8002A47C(arg0->id);

            arg0->unk42 = (((a + 1) * 4 + 0x20) % 16) |
                          (((func_8002A47C(arg0->id) + 9) / 4 + 0x1E0) << 6);
            arg0->sprite_frames =
                SPAD20 + ((s32*)SPAD20)[func_8002A47C(arg0->id) + 1];
        }
    }
}

#undef SPAD20
#undef SPAD9C
