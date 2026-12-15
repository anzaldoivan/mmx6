// rolefeed (3.1 T4): func_800F21A8 of src/rock_08/E9860.c

#include "common.h"
#include "mmx6/x4.h"
extern s16 D_800F6AF8;

void animate_object();
void move_object();

void func_800F21A8(struct X4_AnimatedObj* arg0) {
    u8 temp_v1;

    animate_object();
    move_object(arg0);
    if (arg0->x_vel.val > 0) {
        if ((D_800F6AF8 + 0x6C0) >= arg0->x_pos.i.hi) {
            return;
        }
    } else if (arg0->x_pos.i.hi >= (D_800F6AF8 + 0x740)) {
        return;
    }
    temp_v1 = arg0->animation_step.fields.frame_index;
    if (temp_v1 == 4) {
        return;
    }
    if (temp_v1 == 5) {
        return;
    }
    arg0->action_phase++;
}
