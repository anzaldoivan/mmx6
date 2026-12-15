#include "common.h"
#include "mmx6/x4.h"

extern s32 func_800F9088;
extern s32 D_800F908C;
extern s32 D_800F9090;
extern s32 D_800F9094;
extern s32 D_800F9098;
extern s32 D_800F909C;
extern s32 D_800F90A0;
extern s32 D_800F90A4;
extern s32 D_800F90A8;
extern s32 D_800F90AC;
extern s32 D_800F90B0;
extern s32 D_800F90B4;

void func_800F66FC(void* arg) {
    struct X4_MainObj* arg0 = arg;
    const void* attack;
    const void* hurt;

    if (arg0->on_screen == 0) {
        arg0->attack_box = NULL;
        arg0->hurt_box = NULL;
        return;
    }
    switch (arg0->animation_step.fields.frame_index) {
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        attack = &D_800F90A8;
        hurt = &D_800F90AC;
        break;
    case 101:
    case 102:
        attack = &D_800F9090;
        hurt = &D_800F9094;
        break;
    case 103:
    case 104:
        attack = &D_800F9098;
        hurt = &D_800F909C;
        break;
    case 28:
    case 29:
    case 30:
        attack = &D_800F90A0;
        hurt = &D_800F90A4;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 19:
    case 27:
        attack = &D_800F90B0;
        hurt = &D_800F90B4;
        break;
    default:
        attack = &func_800F9088;
        hurt = &D_800F908C;
        break;
    }
    arg0->attack_box = attack;
    arg0->hurt_box = hurt;
}
