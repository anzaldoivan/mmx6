#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK func_800139A0(M2C_UNK);
void func_80017E24(void);
M2C_UNK play_bgm_xa_track(M2C_UNK, M2C_UNK);
void func_8001D218();
void func_80025F34();
void func_800280F4(void);
void init_checkpoint_positions(void);
M2C_UNK reset_level();
void func_8002C2B8();
void* alloc_sprite_slot();
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800EA760[];

void func_800E9C30(u8* arg0) {
    u8* p;
    u8* q;
    u8 i;

    for (i = 0; i < 16; i++) {
        p = arg0 + 0x26;
        p[i] = 0;
    }
    func_8001D218(p);
    func_80017E24();
    ((void (*)(void))reset_level)();
    func_8002C2B8();
    init_checkpoint_positions();
    func_800280F4();
    func_80025F34();
    background_objects[0].unk3 = 0;
    background_objects[1].unk3 = 0;
    background_objects[2].unk3 = 1;
    play_bgm_xa_track(0, 0x70);
    i = 2;
    do {
        q = alloc_sprite_slot();
        if (q != 0) {
            q[0] = 1;
            q[1] = 0x1C;
            q[2] = i;
        }
        i++;
    } while (i < 8);
    arg0[0x5F] = 0;
    func_800139A0(8);
    arg0[0x38] = 0;
    arg0[2] = 0;
    *(s16*)(arg0 + 0xA) = 3;
    arg0[1]++;
    D_800EA760[0] = 0;
    D_800EA760[1] = 0;
}
