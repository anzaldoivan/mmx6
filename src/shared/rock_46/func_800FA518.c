#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B54C(M2C_UNK*, M2C_UNK*, M2C_UNK, u16);
extern u8 D_8008EAFC;
extern struct X4_BackgroundObj background_objects[3];
extern M2C_UNK D_800FAD20;
extern M2C_UNK D_800FBF20;
extern s16 D_800FD120;

void func_800FA518(u8* arg0) {
    s16 t;

    if (D_8008EAFC == 0) {
        t = (*(u16*)(arg0 + 4))++;
        if (t >= 0x3D) {
            s32 k = 0x200;

            background_objects[2].x_pos.i.hi = 0;
            background_objects[2].y_pos.i.hi = k;
            background_objects[2].unk4C = 1;
            background_objects[1].unk3 = 0;
            background_objects[1].x_pos.i.hi = 0;
            background_objects[1].y_pos.i.hi = k;
            background_objects[1].unk4C = 1;
            ((void (*)())play_sound)(0, 1, 0);
            ((M2C_UNK(*)(M2C_UNK*, M2C_UNK*, M2C_UNK, s32))func_8002B54C)(
                &D_800FBF20, &D_800FAD20, 0x300, D_800FD120);
            load_palette(0x70, &D_800FBF20, 0x30);
            arg0[1]++;
        }
    }
}
