// rolefeed (3.1 T4): func_800EB214 of src/rock_24/E9860.c
#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK player_set_animation(void*, M2C_UNK);
M2C_UNK func_8003CDF0();
void func_8003F000(void* arg0);
M2C_UNK refresh_weapon_state(void*);

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
#undef func_80030ECC
s32 func_80030ECC();
#define func_80030ECC ((M2C_UNK(*)(void*))func_80030ECC)
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_800F6744;
extern void (*D_800F675C[])(s8*);

void func_800EB214(s8* arg0) {
    ((s32*)arg0)[6] = ((s32*)arg0)[2];
    ((s32*)arg0)[7] = ((s32*)arg0)[3];
    animate_object();
    D_800F675C[arg0[5]](arg0);
    if (check_enemy_hits(arg0) < 0) {
        func_800477E4(3, &D_800F6744, arg0);
        func_80049E50(arg0);
        func_8004E654((struct X4_BaseObj*)arg0, 0x12);
        if (arg0[2] != 0) {
            arg0[4] = 4;
        } else {
            arg0[4] = 2;
        }
        return;
    }
    func_80030ECC(arg0);
    if (is_off_screen(arg0, 0xA0, 0xA0) == 0) {
        func_8002CCB0(arg0, 0x30, 0x30);
        return;
    }
    if (arg0[2] != 0) {
        arg0[4] = 4;
    } else {
        arg0[4] = 3;
    }
}
