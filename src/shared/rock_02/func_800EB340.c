// rolefeed (3.1 T4): func_800EB340 of src/rock_02/E9860.c
#include "common.h"
#include "mmx6/x4.h"

extern s16 D_800970AA;
extern struct X4_BackgroundObj background_objects[3];

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
void move_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002EE10(void*);
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);

void func_800EB340(void* arg0) {
    animate_object();
    ((void (*)(void*))move_object)(arg0);
    if (func_80030ECC(arg0) != 0) {
    block_1:
        func_80049E50(arg0);
    } else {
        if (check_enemy_hits(arg0) < 0) {
            // !FAKE: goto into the first arm's call keeps block order; an || chain moved bytes
            goto block_1;
        }
        if (M2C_FIELD(arg0, u8*, 0x70) != 0) {
            // !FAKE: goto into the first arm's call keeps block order; an || chain moved bytes
            goto block_1;
        }
        func_8002EE10(arg0);
        if (M2C_FIELD(arg0, u8*, 0x70) != 0) {
            // !FAKE: goto into the first arm's call keeps block order; an || chain moved bytes
            goto block_1;
        }
        if (is_off_screen(arg0, 0x20, 0x20) == 0) {
            func_8002CCB0(arg0, 0x10, 0x10);
            return;
        }
    }
    M2C_FIELD(arg0, u8*, 4) = 2;
}
