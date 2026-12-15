// rolefeed (3.1 T4): func_800F1B44 of src/rock_05/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
void func_800F2B4C();

void func_800F1B44(void* arg0) {
    func_800F2B4C();
    set_animation(arg0, 5);
    ((void (*)(void*))animate_object)(arg0);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}
