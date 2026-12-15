#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
extern void (*D_800F69F8[])(struct X4_MainObj*);
void animate_object();
M2C_UNK apply_object_motion();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);

void func_800F3380(struct X4_MainObj* self) {
    D_800F69F8[self->action_phase](self);
    animate_object(self);
    apply_object_motion(self);
    func_8002CCB0(self, 0x80, 0x80);
}
