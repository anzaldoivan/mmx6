// rolefeed (3.1 T4): func_800FA924 of src/rock_39/FA000.c
// clang-format off
// clang-format on

#include "common.h"
#include "psyq/libgte.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
s32 set_animation();
void move_object();
void func_800FBAAC(void* self, s32 arg1);
void func_800FF9AC(struct X4_AnimatedObj*);
extern struct X4_BackgroundObj background_objects[3];

#define OFS_X M2C_FIELD(arg0, s16*, 0x84)
#define OFS_Y M2C_FIELD(arg0, s16*, 0x86)
#define U6 M2C_FIELD(arg0, u8*, 6)
#define U7 M2C_FIELD(arg0, u8*, 7)
#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_800FA924(struct X4_AnimatedObj* arg0) {
    s32 angle;
    s32 cnt;
    s32 st;

    angle =
        ratan2(arg0->y_pos.i.hi - (background_objects[0].y_pos.i.hi + OFS_Y),
               (background_objects[0].x_pos.i.hi + OFS_X) - arg0->x_pos.i.hi);
    arg0->x_vel.val = (rcos(angle) << 4) * (arg0->unk7 / 2 + 6);
    arg0->y_vel.val = (rsin(angle) << 4) * (arg0->unk7 / 2 + 6);
    if (arg0->x_vel.val >= 0) {
        arg0->unk15 = 0x40;
    } else {
        arg0->unk15 = 0;
    }
    ((void (*)(struct X4_AnimatedObj*))move_object)(arg0);
    if (ABS(OFS_X - (arg0->x_pos.i.hi - background_objects[0].x_pos.i.hi)) <
        6) {
        if (ABS(OFS_Y - (arg0->y_pos.i.hi - background_objects[0].y_pos.i.hi)) <
            6) {
            play_sound(2, 0x55, arg0);
            start_pad_vibration(6);
            arg0->x_pos.i.hi = background_objects[0].x_pos.i.hi + OFS_X;
            arg0->y_pos.i.hi = background_objects[0].y_pos.i.hi + OFS_Y;
            cnt = U7 + 1;
            arg0->unk7 = cnt;
            if ((s8)cnt >= 8) {
                func_800FBAAC(arg0, 0);
                func_800FF9AC(arg0);
                ((void (*)(struct X4_AnimatedObj*, s32))set_animation)(arg0,
                                                                       0x14);
                arg0->unk7 = 0;
                st = U6 + 1;
            } else {
                if ((s8)cnt == 3) {
                    ((void (*)(struct X4_AnimatedObj*, s32))set_animation)(arg0,
                                                                           0);
                }
                st = U6 - 1;
            }
            arg0->action_phase = st;
        }
    }
}
