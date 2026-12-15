// rolefeed (3.1 T4): func_800E9C84 of src/rock_04/E9860.c
#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800F6720;
extern s32 D_800F6724;
extern s32 D_800F6728;
extern s32 D_800F6A00;

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049E50(void*);
void func_8004E654();
extern M2C_UNK D_800F69F8;
extern M2C_UNK D_800F6A94;

void func_800E9C84(struct X4_BaseObj* self) {
    u8 flags;
    s8 t;
    s8* p;

    if (check_enemy_hits(self) < 0) {
        func_80049E50(self);
        func_800477E4(5, &D_800F69F8, self);
        func_8004E654(self, 0x11);
        t = 2;
        self->state = t;
        return;
    }
    flags = M2C_FIELD(self, u8*, 0x70);
    if ((flags & 0xC) == 0xC || (flags & 3) == 3) {
        func_80049E50(self);
        func_800477E4(5, &D_800F69F8, self);
        t = 2;
        self->state = t;
        return;
    }
    func_80030ECC(self);
    if ((u8)(M2C_FIELD(self, u8*, 2) - 4) < 2) {
        func_8002CCB0(self, 0x40, 0x30);
        p = M2C_FIELD(self, s8**, 0x80);
        t = p[4];
        if (t == 4 && self->unk7 == 0) {
            func_80049E50(self);
            func_800477E4(5, &D_800F69F8, self);
            func_8004E654(self, 0x11);
            t = 2;
            self->state = t;
            return;
        }
        if (p[4] == 2) {
            self->unk7 = 1;
            M2C_FIELD(self, u8*, 2) -= 2;
        }
    } else {
        if (is_off_screen(self, 0x40, 0x30) != 0) {
            self->state = 3;
            return;
        }
        func_8002CCB0(self, 0x40, 0x30);
    }
    apply_object_motion(self);
    animate_object(self);
    ((void (*)(struct X4_BaseObj*))((void**)&D_800F6A94)[self->action])(self);
}
