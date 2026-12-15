#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState();
extern struct X4_PlayerObj g_Player;

void func_800EC580(void* self) {
    M2C_FIELD(self, s32*, 0x80) = 0;
    M2C_FIELD(self, s32*, 0x84) = 0;
    M2C_FIELD(self, s32*, 0x88) = 0;
    M2C_FIELD(self, s32*, 0x8C) = 0;
    M2C_FIELD(self, s32*, 0x90) = 0;
    M2C_FIELD(self, s32*, 0x94) = 0;
    if (M2C_FIELD(self, s8*, 0x2) >= 4) {
        D_8009724F = 0;
        D_800CCEF6 = 1;
        if ((M2C_FIELD(self, s8*, 0x2) == 5) && (g_Player.x_pos.i.hi < 0x3B0)) {
            if (g_Player.y_pos.i.hi < 0x1B0) {
                g_Player.y_pos.i.hi = 0x1B0;
            }
        } else {
            ZeroObjectState(self);
        }
    } else {
        ZeroObjectState(self);
    }
}

#define func_8003744C func_800EC630
#define D_80073C1C D_800F3F58
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
extern void (*D_800F3F6C[])(void*);

void func_800EC66C(s8* arg0) {
    if (g_Player.y_pos.i.hi < 0x1B0) {
        g_Player.y_pos.i.hi = 0x1B0;
    }
    D_800F3F6C[arg0[6]](arg0);
}

#define func_8003744C func_800EC6C8
#define D_80073C1C D_800F3F7C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EC704
#define D_80073C1C D_800F3F8C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EC740
#define D_80073C1C D_800F3FB0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();

extern struct X4_BackgroundObj background_objects[3];
extern void (*D_800F3FC4[])(void*);

void func_800EC77C(void* self) {
    struct X4_BackgroundObj* bg;
    void* a;
    void* b;

    D_800F3FC4[M2C_FIELD(self, s8*, 6)](self);
    if ((u32)(M2C_FIELD(self, u8*, 2) - 8) < 2) {
        bg = background_objects;
        bg[2].y_pos.val += 0xFFFF0000;
        a = M2C_FIELD(self, void**, 0x84);
        b = M2C_FIELD(self, void**, 0x88);
        M2C_FIELD(a, u16*, 0x90)++;
        M2C_FIELD(b, u16*, 0x90)++;
        if (M2C_FIELD(self, s16*, 0x7E)++ >= 0x70) {
            play_sound(5, 3, self);
            bg[2].unk3 = 0;
            if (M2C_FIELD(self, s8*, 6) == 4 && bg[1].unk3 == 0) {
                bg[0].unk28 = 0xB00;
                bg[0].unk2A = 0x3B0;
                M2C_FIELD(self, s8*, 4) = 3;
                M2C_FIELD(a, s8*, 4) = 2;
                M2C_FIELD(b, s8*, 4) = 2;
            }
        }
    }
}

#define func_8003744C func_800EC8A0
#define D_80073C1C D_800F3FD8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EC8DC
#define D_80073C1C D_800F3FE0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC918(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x20) = 0x10000;
    M2C_FIELD(arg0, s32*, 0x28) = -0x1000;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800EC940(void* self) {
    if (F(s16, 0x7C) != 0) {
        F(s16, 0x7C)--;
        return;
    }
    if (F(s32, 0x20) > 0x1FFFF) {
        F(s32, 0x20) = 0x20000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (F(u8, 0x70) & 1) {
        play_sound(2, 0x18, self);
        start_pad_vibration(3);
        {
            // !FAKE: pin the -0x1000 constant so it loads before the first store
            register s32 k asm("$3") = -0x1000;
            F(s32, 0x24) = 0x10000;
            F(s32, 0x20) = 0;
            F(s32, 0x28) = 0;
            F(s32, 0x2C) = k;
        }
        F(s16, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        F(u8, 6)++;
    }
}

#undef F

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800ECA04(void* self) {
    if (F(s16, 0x7C) != 0) {
        F(s16, 0x7C)--;
        return;
    }
    if (F(s32, 0x24) > 0x1FFFF) {
        F(s32, 0x24) = 0x20000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (F(u8, 0x70) & 4) {
        play_sound(2, 0x18, self);
        start_pad_vibration(3);
        F(s32, 0x20) = 0xFFFF0000;
        F(s32, 0x28) = 0x1000;
        F(s32, 0x24) = 0;
        F(s32, 0x2C) = 0;
        F(s16, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        F(u8, 6)++;
    }
}

#undef F

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

void func_800ECAC8(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7C) != 0) {
        M2C_FIELD(arg0, s16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) - 1;
        return;
    }
    if (M2C_FIELD(arg0, s32*, 0x20) <= -0x20000) {
        M2C_FIELD(arg0, s32*, 0x20) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(arg0);
    if (M2C_FIELD(arg0, u8*, 0x70) & 2) {
        play_sound(2, 0x18, arg0);
        start_pad_vibration(3);
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x24) = 0xFFFF0000;
        M2C_FIELD(arg0, s32*, 0x2C) = 0x1000;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800ECB88(void* self) {
    if (F(s16, 0x7C) != 0) {
        F(s16, 0x7C)--;
        return;
    }
    if (F(s32, 0x24) <= -0x20000) {
        F(s32, 0x24) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (F(u8, 0x70) & 8) {
        play_sound(2, 0x18, self);
        start_pad_vibration(3);
        F(s16, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        F(u8, 6) = 0;
    }
}

#undef F

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECC24(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x20) = 0x10000;
    M2C_FIELD(arg0, s32*, 0x28) = -0x1000;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800ECC4C(void* self) {
    if (F(s16, 0x7C) != 0) {
        F(s16, 0x7C)--;
        return;
    }
    if (F(s32, 0x20) > 0x1FFFF) {
        F(s32, 0x20) = 0x20000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (F(u8, 0x70) & 1) {
        play_sound(2, 0x18, self);
        start_pad_vibration(3);
        F(s32, 0x20) = 0xFFFF0000;
        F(s32, 0x28) = 0x1000;
        F(s32, 0x24) = 0;
        F(s32, 0x2C) = 0;
        F(s16, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        F(u8, 6)++;
    }
}

#undef F

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECD10(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

void func_800ECD24(u8* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7C) != 0) {
        M2C_FIELD(arg0, s16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) - 1;
        return;
    }
    if (M2C_FIELD(arg0, s32*, 0x20) <= -0x20000) {
        M2C_FIELD(arg0, s32*, 0x20) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(arg0);
    if (M2C_FIELD(arg0, u8*, 0x70) & 2) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x18, arg0);
        ((void (*)(s32))start_pad_vibration)(3);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
        ((void (*)(s32, s32, s32))func_8002943C)(0x3C, 2, 1);
        M2C_FIELD(arg0, u8*, 0x6) = 0;
    }
}

#include "common.h"

void func_800ECDC0(u8* arg0) {
    arg0[0x8C] = 0;
    *(s32*)(arg0 + 0x20) = 0xFFFF0000;
    *(s32*)(arg0 + 0x24) = 0xFFFF0000;
    *(s32*)(arg0 + 0x28) = 0x1000;
    *(s32*)(arg0 + 0x2C) = 0;
    arg0[6] = 3;
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECDE8(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

void func_800ECDFC(u8* arg0) {
    *(s32*)(arg0 + 0x20) = 0xFFFF0000;
    *(s32*)(arg0 + 0x24) = 0xFFFF0000;
    *(s32*)(arg0 + 0x28) = 0x1000;
    *(s32*)(arg0 + 0x2C) = 0;
    arg0[6] = 3;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

void func_800ECE20(struct X4_MainObj* self) {
    if (self->unk7C != 0) {
        self->unk7C--;
        return;
    }
    if (self->x_speed > 0x1FFFF) {
        self->x_speed = 0x20000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (self->collision_flags & 1) {
        play_sound(2, 0x18, self);
        ((void (*)(s32))start_pad_vibration)(3);
        self->unk7C = 0x3C;
        func_8002943C(0x3C, 2, 1);
        self->action_phase = 0;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ECEC0(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800ECED4(void* arg0) {
    if (F(s16, 0x7C) != 0) {
        F(s16, 0x7C) = F(u16, 0x7C) - 1;
        return;
    }
    if (F(s32, 0x20) <= -0x20000) {
        F(s32, 0x20) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(arg0);
    if (F(u8, 0x70) & 2) {
        play_sound(2, 0x18, arg0);
        start_pad_vibration(3);
        F(s32, 0x20) = 0x10000;
        F(s32, 0x28) = -0x1000;
        F(s16, 0x7C) = 0x3C;
        func_8002943C(0x3C, 2, 1);
        F(u8, 6) = 1;
    }
}

#undef F

#include "common.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 random_byte();

void func_800ECF84(u8* arg0) {
    s16 var_v0_2;
    s8 temp_v1;

    if (random_byte() & 1) {
        M2C_FIELD(arg0, s16*, 0xA) = 0xB80;
        M2C_FIELD(arg0, u8*, 0x8E) =
            (M2C_FIELD(arg0, u8*, 0x8E) + 0x10) & 0x1F0;
    } else {
        M2C_FIELD(arg0, s16*, 0xA) = 0xC20;
        M2C_FIELD(arg0, u8*, 0x8E) = (M2C_FIELD(arg0, u8*, 0x8E) + 1) & 0xF;
    }
    temp_v1 = M2C_FIELD(arg0, s8*, 0x8E);
    if (temp_v1 == 3) {
        var_v0_2 = 0xB80;
        // !FAKE: goto into the shared store block for both matching counter values
        goto block_7;
    }
    if (temp_v1 == 0x30) {
        var_v0_2 = 0xC20;
    block_7:
        M2C_FIELD(arg0, s16*, 0xA) = var_v0_2;
        M2C_FIELD(arg0, u8*, 0x8E) = 0;
    }
    {
        // !FAKE: numeric pin loads the -0x1000 constant early into the second return register
        register s32 b asm("$3") = -0x1000;
        M2C_FIELD(arg0, s32*, 0x24) = 0x10000;
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, s32*, 0x28) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = b;
        M2C_FIELD(arg0, u8*, 0x6) = 2;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED02C(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK apply_object_motion();
extern s16 D_80097222;

void func_800ED040(struct X4_MainObj* self) {
    s32 v;

    if (self->unk7C != 0) {
        self->unk7C--;
        return;
    }
    if (self->y_speed > 0x2FFFF) {
        self->y_speed = 0x30000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (self->y_pos.i.hi < D_80097222 + 0x90) {
        v = self->gravity;
        if (v < 0) {
            self->gravity = -v;
        }
    }
    if (self->y_speed < 0) {
        self->y_speed = -0x10000;
        self->gravity = 0x1000;
        self->unk7C = 0x5A;
        self->action_phase = 4;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED0F8(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK apply_object_motion();
extern s16 D_80097222;

void func_800ED10C(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7C) != 0) {
        M2C_FIELD(arg0, s8*, 0x8D) = 1;
        M2C_FIELD(arg0, s16*, 0x7C)--;
        return;
    }
    M2C_FIELD(arg0, s8*, 0x8D) = 0;
    if (M2C_FIELD(arg0, s32*, 0x24) <= -0x20000) {
        M2C_FIELD(arg0, s32*, 0x24) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(arg0);
    if (D_80097222 + 0x1A0 < M2C_FIELD(arg0, s16*, 0xE)) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0x5A;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#include "common.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800ED190(void* arg0) {
    s32 x = D_800970AA;

    if (M2C_FIELD(arg0, s16*, 0xA) < x) {
        M2C_FIELD(arg0, s32*, 0x20) = 0x10000;
        M2C_FIELD(arg0, s32*, 0x28) = -0x1000;
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, u8*, 0x6) = M2C_FIELD(arg0, u8*, 0x6) + 1;
        return;
    }
    M2C_FIELD(arg0, s32*, 0x20) = 0xFFFF0000;
    M2C_FIELD(arg0, s32*, 0x28) = 0x1000;
    M2C_FIELD(arg0, s32*, 0x24) = 0;
    M2C_FIELD(arg0, s32*, 0x2C) = 0;
    M2C_FIELD(arg0, u8*, 0x6) = 3;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

extern s16 D_800970AA;
M2C_UNK apply_object_motion();

void func_800ED1F8(struct X4_MainObj* self) {
    if (self->unk7C != 0) {
        self->unk7C--;
        return;
    }
    if (self->x_speed > 0x1FFFF) {
        self->x_speed = 0x20000;
    }
    if (((self->x_pos.i.hi - D_800970AA) < 0
             ? (D_800970AA - self->x_pos.i.hi)
             : (self->x_pos.i.hi - D_800970AA)) < 0x30 ||
        self->x_pos.i.hi > 0xE90) {
        self->y_speed = 0x10000;
        self->gravity = -0x1000;
        self->x_speed = 0;
        self->x_accel = 0;
        self->unk7C = 0x32;
        self->action_phase++;
        return;
    }
    apply_object_motion(self);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK apply_object_motion();
extern s16 D_80097222;

void func_800ED2B8(struct X4_MainObj* self) {
    s32 v;

    if (self->unk7C != 0) {
        self->unk7C--;
        return;
    }
    if (self->y_speed > 0x2FFFF) {
        self->y_speed = 0x30000;
    }
    ((void (*)(void*))apply_object_motion)(self);
    if (self->y_pos.i.hi < D_80097222 + 0xC0) {
        v = self->gravity;
        if (v < 0) {
            self->gravity = -v;
        }
    }
    if (self->y_speed < 0) {
        self->y_speed = -0x10000;
        self->gravity = 0x1000;
        self->unk7C = 0x5A;
        self->action_phase = 4;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK apply_object_motion();
extern s16 D_800970AA;

void func_800ED370(struct X4_MainObj* self) {
    s32 d;
    s16 x;
    u16 xu;

    if (self->unk7C != 0) {
        self->unk7C--;
        return;
    }
    if (self->x_speed <= -0x20000) {
        self->x_speed = -0x20000;
    }
    x = self->x_pos.i.hi;
    xu = self->x_pos.u.hi;
    d = x - D_800970AA;
    if ((d < 0 ? D_800970AA - x : d) < 0x30 || (s16)xu < 0xCE0) {
        self->y_speed = 0x10000;
        self->gravity = -0x1000;
        self->x_speed = 0;
        self->x_accel = 0;
        self->unk7C = 0x32;
        self->action_phase = 2;
        return;
    }
    ((void (*)())apply_object_motion)(self, x, xu);
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK apply_object_motion();
extern s16 D_80097222;

void func_800ED424(void* arg0) {
    if (M2C_FIELD(arg0, s16*, 0x7C) != 0) {
        M2C_FIELD(arg0, u8*, 0x8D) = 1;
        M2C_FIELD(arg0, s16*, 0x7C) -= 1;
        return;
    }
    M2C_FIELD(arg0, u8*, 0x8D) = 0;
    if (M2C_FIELD(arg0, s32*, 0x24) <= -0x20000) {
        M2C_FIELD(arg0, s32*, 0x24) = -0x20000;
    }
    ((void (*)(void*))apply_object_motion)(arg0);
    if ((D_80097222 + 0x160) < M2C_FIELD(arg0, s16*, 0xE)) {
        M2C_FIELD(arg0, u8*, 0x6) = 0;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];

void func_800ED4A4(struct X4_MainObj* arg0) {
    if ((u32)((u8)arg0->unk2 - 8) < 2) {
        background_objects[0].unk28 = background_objects[0].unk2A;
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
    arg0->unk7C = 0x78;
    arg0->action_phase++;
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_80090D5C;
extern s16 D_80097430;
extern s16 D_800CF854;

void func_800ED514(void* arg0) {
    D_800CF854 = 0x1F;
    D_80097430 = 0x3E0;
    D_80090D5C = 0x7C00;
    D_800C4560 |= 1;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_8002B2F8(s32);                                  /* extern */
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s16 D_80090D5C;
extern s16 D_80097430;
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800CF854;

void func_800ED55C(void* arg0) {
    s32 var_s0;

    func_8002B2F8(0);
    var_s0 = 0xB;
    D_80090D5C = 0;
    D_80097430 = 0;
    D_800CF854 = 0;
    g_playthrough_state.enable_boss = 0;
    g_playthrough_state.boss_ptr = 0;
    D_8009724F = 0;
    do {
        func_80049EBC(arg0, 1, 0x40, 0x40);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED5EC(void* arg0) {
    if ((u32)(M2C_FIELD(arg0, u8*, 2) - 8) >= 2U) {
        M2C_FIELD(arg0, s8*, 4) = 3;
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void set_boss_level();
s32 func_80027BA0();

extern struct X4_PlayerObj g_Player;
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800F3F14;

void func_800ED610(struct X4_MainObj* self) {
    if (self->unk2 == 4) {
        if (g_Player.y_pos.i.hi >= 0xA11) {
            D_8009724F = 1;
        }
    }
    if (g_Player.action == 0x14) {
        g_playthrough_state.gameplay_locked = 1;
        if (self->unk2 == 4) {
            func_80027BA0(0, 0x4C0, 0x930, &D_800F3F14);
        }
        g_playthrough_state.enable_boss = 1;
        M2C_FIELD(&g_playthrough_state, u8*, 0x8C) = 0x7F;
        set_boss_level();
        g_playthrough_state.unk25 = 0;
        g_playthrough_state.boss_ptr = self;
        self->unk7E = 3;
        self->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();        /* extern */
M2C_UNK func_8003D330(); /* extern */
#include "mmx6/state.h"

void func_800ED6E8(void* arg0) {
    s8 kind;

    if (--M2C_FIELD(arg0, s16*, 0x7E) == 0) {
        play_sound(0, 0xE, 0);
        M2C_FIELD(arg0, u16*, 0x7E) = 3;
    }
    if (!(D_80097420.frame_counter & 1)) {
        if ((s8)++M2C_FIELD(arg0, u8*, 0x5C) == 0x7F) {
            func_8003D330();
            kind = M2C_FIELD(arg0, s8*, 0x2);
            if (kind == 4) {
                M2C_FIELD(arg0, u8*, 0x5) = 2;
            } else if (kind == 5) {
                M2C_FIELD(arg0, u8*, 0x5) = 3;
            } else if (kind == 6) {
                M2C_FIELD(arg0, u8*, 0x5) = 4;
            } else if (kind == 7) {
                M2C_FIELD(arg0, u8*, 0x5) = 5;
            } else if (kind == 0xA) {
                M2C_FIELD(arg0, u8*, 0x5) = 7;
            }
            M2C_FIELD(arg0, u8*, 0x6) = 0;
        }
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

void func_800ED7D8(void* arg0) {
    struct X4_BackgroundObj* bg;

    if (!(D_80097420.frame_counter & 3)) {
        func_80029478(3, 2, 1);
    }
    bg = background_objects;
    bg[2].y_pos.val += 0x8000;
    if (bg[2].y_pos.i.hi >= 0x6B0) {
        play_sound(5, 3, arg0);
        M2C_FIELD(arg0, u8*, 6)++;
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s16 D_80097222;

void func_800ED860(void* arg0) {
    if (!(D_80097420.frame_counter & 3)) {
        func_80029478(3, 2, 1);
    }
    if (!(D_80097420.frame_counter & 0x1F)) {
        play_sound(2, 3, arg0);
    }
    M2C_FIELD(arg0, s32*, 0xC) = (s32)(M2C_FIELD(arg0, s32*, 0xC) + 0xFFFF0000);
    if ((D_80097222 + 0xC0) >= M2C_FIELD(arg0, s16*, 0xE)) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void set_boss_level();

extern struct X4_EngineObj g_playthrough_state;

void func_800ED904(struct X4_MainObj* self) {
    g_playthrough_state.enable_boss = 1;
    M2C_FIELD(&g_playthrough_state, u8*, 0x8C) = 0x7F;
    set_boss_level(0);
    g_playthrough_state.unk25 = 0;
    g_playthrough_state.boss_ptr = self;
    self->unk7E = 3;
    self->action_phase++;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */
M2C_UNK func_8003D330();              /* extern */

void func_800ED968(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7E) == 0) {
        play_sound(0, 0xE, 0);
        M2C_FIELD(arg0, s16*, 0x7E) = 3;
    }
    if (!(D_80097420.frame_counter & 1)) {
        if (++M2C_FIELD(arg0, s8*, 0x5C) == 0x7F) {
            func_8003D330();
            M2C_FIELD(arg0, u8*, 5) = 6;
            M2C_FIELD(arg0, s32*, 0x20) = 0;
            M2C_FIELD(arg0, s32*, 0x28) = 0;
            M2C_FIELD(arg0, s32*, 0x24) = 0xFFFF0000;
            M2C_FIELD(arg0, s32*, 0x2C) = 0x1000;
            M2C_FIELD(arg0, u8*, 6) = 4;
            play_sound(5, 1, arg0);
            start_pad_vibration(4);
        }
    }
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EDA3C(void) {
    ZeroObjectState();
}

// clang-format off
#define func_80050DFC func_800EDA5C
#define D_80078DD4 D_800F4008
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#include "common.h"

#define M2C_UNK s32

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800EDAB8(s32 arg0) {
    animate_object();
    move_object(arg0);
}

#include "common.h"

void func_800EDAE4(void) {
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_05.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_BackgroundObj background_objects[3];

void func_800EDAEC(void* arg0) {
    if ((u32)D_80097420.frame_counter ==
        (u32)D_80097420.frame_counter / 10 * 10) {
        M2C_FIELD(arg0, u8*, 0x92) = (M2C_FIELD(arg0, u8*, 0x92) + 1) & 3;
        if (M2C_FIELD(arg0, s16*, 0xA) == 0xCE0) {
            background_objects[2].unk40 =
                D_800F3F0C[M2C_FIELD(arg0, u8*, 0x92)] - 0xCA0;
        } else {
            background_objects[2].unk40 =
                D_800F3F0C[M2C_FIELD(arg0, u8*, 0x92)] - 0xB20;
        }
    }
    background_objects[2].unk4C = 1;
}

// clang-format off
#define func_800EE5CC func_800EDB90
#define D_800F77B0 D_800F4020
#define D_800F77B4 D_800F4024
#define D_800F77B8 D_800F4028
#define D_800F77EC D_800F405C
#include "../shared/rock_03/func_800EE5CC.c"
#undef func_800EE5CC
#undef D_800F77B0
#undef D_800F77B4
#undef D_800F77B8
#undef D_800F77EC
// clang-format on

#define func_800EE70C func_800EDCD0
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EE70C.c"
#undef func_800EE70C
#undef g_Player

#define func_800EE800 func_800EDDC4
#define D_80097420 D_80097420
#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;

#define FU16(p, o) (*(u16*)((u8*)(p) + (o)))

void func_800EDDC4(u8* arg0) {
    s32 a;
    s32 b;
    void* t;

    a = FU16(arg0, 0x80) + 1;
    b = FU16(arg0, 0x82) - 1;
    FU16(arg0, 0x80) = a;
    FU16(arg0, 0x82) = b;
    if (!(D_80097420.frame_counter & 1)) {
        g_Player.x_pos.i.hi = a;
    } else {
        g_Player.x_pos.i.hi = b;
    }
    if (D_80097420.transition.active == 0) {
        background_objects[0].unk44 = 1;
        background_objects[1].unk44 = 1;
        background_objects[2].unk44 = 1;
        g_Player.x_pos.i.hi = FU16(arg0, 0x84);
        t = *(void**)(arg0 + 0x88);
        g_playthrough_state.unk10 = 0;
        g_playthrough_state.unk11 = 0;
        g_playthrough_state.unk12 = 0;
        g_playthrough_state.unk13 = 0;
        g_playthrough_state.unk14 = 0;
        g_playthrough_state.unk15 = 0;
        g_playthrough_state.unk16 = 0;
        g_playthrough_state.unk17 = 0;
        g_playthrough_state.unk19 = 0;
        g_Player.terrain_box = t;
    }
}
#undef func_800EE800
#undef D_80097420

#define func_800EE8C4 func_800EDE88
#define background_objects background_objects
#include "../shared/commander_yammark/func_800EE8C4.c"
#undef func_800EE8C4
#undef background_objects

// clang-format off
#define func_800EE9C4 func_800EDF88
#define D_80097420 D_80097420
#define D_800F782C D_800F409C
#include "../shared/rock_03/func_800EE9C4.c"
#undef func_800EE9C4
#undef D_80097420
#undef D_800F782C

#define func_800EEDB8 func_800EE37C
#define D_80097420 D_80097420
#define D_800F782C D_800F409C
#include "../shared/rock_03/func_800EEDB8.c"
#undef func_800EEDB8
#undef D_80097420
#undef D_800F782C
// clang-format on

#define func_800EA1D8 func_800EE488
#define D_800FAA64 D_800F4068
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

#define func_800EEF10 func_800EE4D4
#define D_800F7808 D_800F4078
#include "../shared/commander_yammark/func_800EEF10.c"
#undef func_800EEF10
#undef D_800F7808

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800EE550(struct ObjectHeader* arg0) {
    if (arg0->state == 2) {
        ((M2C_UNK(*)())despawn_object)();
        return;
    }
    func_8002CA54();
}

#define func_800EEFCC func_800EE590
#define g_Player g_Player
#include "../shared/commander_yammark/func_800EEFCC.c"
#undef func_800EEFCC
#undef g_Player

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EE608(void* arg0) {
    if ((D_800CCEF6 == 0) && (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA))) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x5A;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 D_800970AA;

void func_800EE654(void* arg0) {
    if (D_800970AA >= M2C_FIELD(arg0, s16*, 0xA)) {
        M2C_FIELD(arg0, u16*, 0x84) = (u16)D_800970AA;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s8*, 5) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800EE690
#define D_80073C1C D_800F4090
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_8003744C func_800EE6CC
#define D_80073C1C D_800F412C
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#define func_800EF144 func_800EE708
#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800139F4(M2C_UNK);
extern s16 D_800970AA;

void func_800EE708(void* arg0) {
    s32 temp_a0;
    s32 temp_a1;

    M2C_FIELD(arg0, u16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) + 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x80) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a1;
    temp_a0 = M2C_FIELD(arg0, u16*, 0x82) - 1;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a0;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a1;
    } else {
        D_800970AA = temp_a0;
    }
    if (M2C_FIELD(arg0, s16*, 0x7C) >= 0x1D) {
        func_800139F4(8);
        D_800CCEDF = M2C_FIELD(arg0, u8*, 2) | 0x40;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF144

#define func_800EF1E8 func_800EE7AC
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800139F4(M2C_UNK);
extern s16 D_800970AA;

void func_800EE7AC(void* arg0) {
    s32 temp_a0;
    s32 temp_a1;

    M2C_FIELD(arg0, u16*, 0x7C) = M2C_FIELD(arg0, u16*, 0x7C) + 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x80) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a1;
    temp_a0 = M2C_FIELD(arg0, u16*, 0x82) - 1;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a0;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a1;
    } else {
        D_800970AA = temp_a0;
    }
    if (M2C_FIELD(arg0, s16*, 0x7C) >= 0x1D) {
        func_800139F4(8);
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF1E8

#define func_800EF27C func_800EE840
#define D_80097420 D_80097420
#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#include "mmx6/x4.h"

extern s16 D_800970AA;

void func_800EE840(void* arg0) {
    s32 temp_a1;
    s32 temp_a2;

    temp_a2 = M2C_FIELD(arg0, u16*, 0x80) - 1;
    temp_a1 = M2C_FIELD(arg0, u16*, 0x82) + 1;
    M2C_FIELD(arg0, u16*, 0x80) = temp_a2;
    M2C_FIELD(arg0, u16*, 0x82) = temp_a1;
    if (!(D_80097420.frame_counter & 1)) {
        D_800970AA = temp_a2;
    } else {
        D_800970AA = temp_a1;
    }
    if (D_80097420.transition.active == 0) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}
#undef func_800EF27C
#undef D_80097420

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EE8A8(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SCRATCH_9C (*(s32**)0x1F80009C)
#define SCRATCH_4C (*(u8**)0x1F80004C)

s32 set_animation();
void* func_8002C458();
s32 random_byte();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern s32 D_80074FBC;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F414C;
extern s32 D_800F4154;
extern s32 D_800F42B4;
extern u16 D_800F447C;
extern u16 D_800F447E;
#define D_800F447E_S16 (*(s16*)&D_800F447E)
extern s16 D_800F4480;
#define D_800F4480_S16 (*(u16*)&D_800F4480)
extern s16 D_800F4482;
extern s16 D_800F4484;
extern s16 D_800F4486;
extern s16 D_800F448E;
extern s32 D_800F4490;

#include "../shared/rock_05/func_800EE8C8.c"
#undef D_800F4480_S16

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

s32 play_sound();
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 random_byte();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
void func_800F04CC(void*);

extern u8 D_800E9860[];
extern M2C_UNK D_8007433C;
extern s32 D_80074FBC;
extern void (*D_800F4358[])(void*);
extern u16 D_800F447E;
extern s32 D_800F4490;

#define B(p, o) M2C_FIELD(p, s8*, o)
#define UB(p, o) M2C_FIELD(p, u8*, o)

#include "../shared/rock_05/func_800EEC40.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();

extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800F4350[];
extern void (*D_800F4388[])(void*);
extern s16 D_800F4482;
extern s16 D_800F4484;
extern s16 D_800F4486;
extern s16 D_800F448E;

#include "../shared/rock_05/func_800EF0FC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_9C (*(s32**)0x1F80009C)
#define SCRATCH_20 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_8002A47C(s32);
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F4330;

#include "../shared/rock_05/func_800EF3FC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_4C (*(u8**)0x1F80004C)

void* enemy_slot_alloc();
s32 ZeroObjectState();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);

extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F4490;

#include "../shared/rock_05/func_800EF55C.c"

#include "../shared/rock_05/func_800EF6D0.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define SCRATCH_4C (*(u8**)0x1F80004C)

s32 set_animation();
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800F4480;
extern s16 D_800F4484;

#include "../shared/rock_05/func_800EF7D4.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_4C (*(u8**)0x1F80004C)

void animate_object();
void move_object();
extern s16 D_800F4480;

#include "../shared/rock_05/func_800EF9B8.c"

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
s32 random_byte();   /* extern */
extern s16 D_800F4480;

/* one arm per coin flip; the result-ignoring calls go through a void fn-ptr cast (C0103) */
#define ARM(off)                                                               \
    {                                                                          \
        s32 temp_v1 = M2C_FIELD(arg0, s16*, 0xE) - (off);                      \
        s32 temp_v0 = temp_v1 - D_800F4480;                                    \
        if (temp_v0 >= 0 ? temp_v0 < 0x10 : (D_800F4480 - temp_v1) < 0x10) {   \
            ((void (*)(void*, s32))set_animation)(arg0, 0);                    \
            M2C_FIELD(arg0, s16*, 0x7C) = 0x32;                                \
            if (D_800CCF5F < 2) {                                              \
                M2C_FIELD(arg0, s16*, 0x7E) = 3;                               \
            } else if (D_800CCF5F == 3) {                                      \
                M2C_FIELD(arg0, s16*, 0x7E) = 4;                               \
            } else {                                                           \
                M2C_FIELD(arg0, s16*, 0x7E) = 5;                               \
            }                                                                  \
            M2C_FIELD(arg0, u8*, 6) = 2;                                       \
        } else {                                                               \
            if (M2C_FIELD(arg0, s16*, 0xE) > D_800F4480 + (off)) {             \
                ((void (*)(void*, s32))set_animation)(arg0, 3);                \
                M2C_FIELD(arg0, s32*, 0x24) = 0x50000;                         \
            } else {                                                           \
                ((void (*)(void*, s32))set_animation)(arg0, 4);                \
                M2C_FIELD(arg0, s32*, 0x24) = 0xFFFB0000;                      \
            }                                                                  \
            M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;             \
        }                                                                      \
    }

#include "../shared/rock_05/func_800EFAD4.c"

#undef ARM

#include "common.h"
#define M2C_UNK s32

#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define S8(p, o) (*(s8*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))

s32 set_animation();
void animate_object();
void move_object();
extern u8 D_800E9860[];
extern s8 D_800CCF5C;
extern s16 D_800F4480;

#include "../shared/rock_05/func_800EFCA8.c"

#include "../shared/rock_05/func_800EFE14.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_9C (*(s32**)0x1F80009C)
#define SCRATCH_4C (*(u8**)0x1F80004C)
#define SCRATCH_20 (*(s32**)0x1F800020)

s32 play_sound();
s32 set_animation();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 func_8002A47C(s32);
extern M2C_UNK D_8007433C;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern s32 D_800F4150;
extern s32 D_800F4158;
extern s32 D_800F4330;
extern s16 D_800F4484;

#include "../shared/rock_05/func_800EFFBC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 random_byte();
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F01FC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

void animate_object();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
void move_object();
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800F447E;
#define D_800F447E_S16 (*(s16*)&D_800F447E)

#include "../shared/rock_05/func_800F0318.c"

#include "common.h"

#define M2C_UNK s32

void animate_object();
void move_object();
extern u16 D_800F447E;
extern s16 D_800970AA;

#include "../shared/rock_05/func_800F0408.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD (*(u8**)0x1F80004C)

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();

extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800F4350[];
extern s16 D_800F4482;
extern s16 D_800F4484;
extern s16 D_800F4486;
extern s16 D_800F448E;

#include "../shared/rock_05/func_800F04CC.c"

// clang-format off
INCLUDE_ASM("rock_05/nonmatchings/E9860", func_800F06F0);
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
void animate_object();
void* func_8002C458();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 random_byte();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);
extern u16 D_800F447E; /* TU spelling (func_800EEC40) */
#define D_800F447E_S16 (*(s16*)&D_800F447E)
extern s16 D_800F4480;

#define SPAWN3(self)                                                           \
    {                                                                          \
        M2C_FIELD(M2C_FIELD(self, void**, 0x7C), s8*, 7) = 1;                  \
        for (i = 0; i < 3; i++) {                                              \
            r[i] = (u8)((u32)random_byte() % 11);                              \
        }                                                                      \
        if (r[0] == r[1]) {                                                    \
            r[1] = (r[0] + 5) % 11;                                            \
        }                                                                      \
        if (r[2] == r[0] || r[2] == r[1]) {                                    \
            r[2] = (r[0] + 1) % 11;                                            \
            if (r[2] == r[1]) {                                                \
                r[2] = (r[2] + 5) % 11;                                        \
            }                                                                  \
        }                                                                      \
        for (i = 0; i < 3; i++) {                                              \
            struct X4_BaseObj* child = func_8002C458();                        \
            if (child != NULL) {                                               \
                child->active = 0x41;                                          \
                child->id = 0x12;                                              \
                child->unk2 = 2;                                               \
                child->bg_offset = self->bg_offset;                            \
                child->x_pos.i.hi = self->x_pos.i.hi;                          \
                child->y_pos.i.hi = self->y_pos.i.hi;                          \
                child->unk15 = self->unk15;                                    \
                M2C_FIELD(child, void**, 0x7C) =                               \
                    M2C_FIELD(self, void**, 0x7C);                             \
                child->unk7 = r[i] + 1;                                        \
            }                                                                  \
        }                                                                      \
    }

#include "../shared/rock_05/func_800F0EE4.c"

// clang-format off
#define func_80050DFC func_800F1384
#define D_80078DD4 D_800F4344
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#include "../shared/rock_05/func_800F13E0.c"

#define func_8003744C func_800F14D4
#define D_80073C1C D_800F4394
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK); /* extern */

void func_800F1510(void* arg0) {
    func_8003D308(0x14, 0x40);
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SCRATCH_4C (*(u8**)0x1F80004C)

void* alloc_class3_slot();
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern u8 D_800F448C;

#include "../shared/rock_05/func_800F1548.c"

#include "common.h"
#define M2C_UNK s32

void animate_object();
void move_object();
extern s32 D_800F4144;
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F1604.c"

#include "../shared/rock_05/func_800F1678.c"

// clang-format off
#define func_800F53D0 func_800F16DC
#define func_800F82C0 animate_object
#include "../shared/rock_02/func_800F53D0.c"
#undef func_800F53D0
#undef func_800F82C0
// clang-format on

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();   /* extern */
void animate_object(); /* extern */
s32 func_80040498();   /* extern */

void func_800F172C(void* arg0) {
    animate_object();
    if (func_80040498() == 0) {
        set_animation(arg0, 1);
        D_80097240 = 2;
        M2C_FIELD(arg0, s16*, 0x7C) = 2;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();        /* extern */
void animate_object();   /* extern */
M2C_UNK func_8003D330(); /* extern */
extern s8 D_800CCF5C;
extern s32 D_800F4148;
extern u8 D_800F448C;

#include "../shared/rock_05/func_800F1788.c"

#define func_8003744C func_800F1850
#define D_80073C1C D_800F43B4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F188C.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object(); /* extern */
void move_object();    /* extern */

void func_800F18D8(void* arg0) {
    if (M2C_FIELD(arg0, u8*, 0x70) & 1) {
        M2C_FIELD(arg0, s32*, 0x20) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        return;
    }
    animate_object(arg0);
    move_object(arg0);
}

#include "../shared/rock_05/func_800F1930.c"

// clang-format off
#define func_800F6954 func_800F19A8
#define func_800F82C0 animate_object
#include "../shared/rock_02/func_800F6954.c"
#undef func_800F6954
#undef func_800F82C0
// clang-format on

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SCRATCH_4C (*(u8**)0x1F80004C)

s32 play_sound();
void animate_object();
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800F4484;

#include "../shared/rock_05/func_800F19F8.c"

#define func_8003744C func_800F1AC4
#define D_80073C1C D_800F43D0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F1B00.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
void func_800F2B4C();

#include "../shared/rock_05/func_800F1B44.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
void animate_object();
void* func_8002C458();
void func_800F2B4C();

#include "../shared/rock_05/func_800F1B88.c"

#include "../shared/rock_05/func_800F1C48.c"

#define func_8003744C func_800F1CAC
#define D_80073C1C D_800F43E0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F1CE8.c"

#include "../shared/rock_05/func_800F1D4C.c"

#include "../shared/rock_05/func_800F1E60.c"

#define func_8003744C func_800F1EDC
#define D_80073C1C D_800F43F4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F1F18.c"

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
void animate_object();
void move_object();
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F1F64.c"

#include "common.h"
#define M2C_UNK s32

#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define F32(p, o) (*(s32*)((u8*)(p) + (o)))

s32 set_animation();
void animate_object();
void move_object();
extern s16 D_800F4480;

#define SETB                                                                   \
    {                                                                          \
        S16(arg0, 0xE) = D_800F4480 + 0x438;                                   \
        ((void (*)(void*, s32))set_animation)(arg0, 0);                        \
        S16(arg0, 0x7C) = 0x32;                                                \
        F8(arg0, 6)++;                                                         \
        return;                                                                \
    }

#include "../shared/rock_05/func_800F2030.c"
#undef SETB

#include "../shared/rock_05/func_800F20D8.c"

#include "../shared/rock_05/func_800F213C.c"

#include "../shared/rock_05/func_800F21AC.c"

#include "../shared/rock_05/func_800F2218.c"

#include "../shared/rock_05/func_800F2284.c"

#define func_8003744C func_800F22E8
#define D_80073C1C D_800F4414
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F2324.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */
void animate_object();                /* extern */
void move_object();                   /* extern */
extern u16 D_800F447E;
#define D_800F447E_S (*(s16*)&D_800F447E)

#include "../shared/rock_05/func_800F23B0.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SCRATCH_4C (*(u8**)0x1F80004C)

s32 set_animation(); /* extern */
extern s32 D_80074FBC;
extern s32 D_800F414C;
extern s32 D_800F4154;
extern s32 D_800F42B4;
extern u16 D_800F447E;
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F2478.c"

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
void move_object();
extern s32 D_800F4148;
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F2560.c"

#define func_8003744C func_800F2608
#define D_80073C1C D_800F4430
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */
s32 random_byte();   /* extern */
extern s16 D_800F4480;

void func_800F2644(void* arg0) {
    s32 temp_v0;
    s32 temp_v1;

    M2C_FIELD(arg0, s16*, 0x7E) = (s16)((random_byte() & 1) + 1);
    temp_v1 = M2C_FIELD(arg0, s16*, 0xE) - 0x460;
    temp_v0 = temp_v1 - D_800F4480;
    if (temp_v0 >= 0) {
        if (temp_v0 < 0x11) {

        } else {
            // !FAKE: per-sign range test needs the goto (C0144); a duplicated call moved bytes
            goto block_4;
        }
    } else if ((D_800F4480 - temp_v1) >= 0x11) {
    block_4:
        set_animation(arg0, 4);
    }
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0xFFFB0000;
    M2C_FIELD(arg0, s32*, 0x68) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "../shared/rock_05/func_800F26D4.c"

#include "../shared/rock_05/func_800F272C.c"

#include "common.h"
#define M2C_UNK s32

extern u16 D_800F447E;
void animate_object();
M2C_UNK apply_object_motion();

#include "../shared/rock_05/func_800F2798.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();  /* extern */
void func_800F2B4C(); /* extern */

void func_800F2860(void* arg0) {
    func_800F2B4C();
    set_animation(arg0, 3);
    M2C_FIELD(arg0, s32*, 0x20) = 0;
    M2C_FIELD(arg0, s32*, 0x28) = 0;
    M2C_FIELD(arg0, s32*, 0x24) = 0x50000;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define SPAD (*(u8**)0x1F80004C)
#define FU8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define FP(p, o) (*(void**)((u8*)(p) + (o)))

s32 set_animation();
void animate_object();
void move_object();
s32 random_byte();
void func_800F2B4C();
extern s32 D_800F4144;
extern s16 D_800F4480;

#include "../shared/rock_05/func_800F28AC.c"

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
void animate_object();
void func_800F2B4C();
extern s32 D_800F4148;

#define F(type, off) M2C_FIELD(self, type*, off)

#include "../shared/rock_05/func_800F2970.c"

#undef F

#define func_8003744C func_800F2A0C
#define D_80073C1C D_800F4450
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "../shared/rock_05/func_800F2A48.c"

#include "../shared/rock_05/func_800F2A9C.c"

#include "../shared/rock_05/func_800F2AF0.c"

#include "common.h"

extern s16 D_800970AA;

void func_800F2B4C(u8* e) {
    s16 x = *(s16*)(e + 0xA);

    if (D_800970AA < x) {
        e[0x15] = 0;
    } else {
        e[0x15] = 0x40;
    }
}

#include "common.h"

void func_800F2B7C(void) {
}

// clang-format off
#define func_80050DFC func_800F2B84
#define D_80078DD4 D_800F4470
#define func_8002CB50 func_8002F288
#include "../shared/main/func_80050DFC.c"
#undef func_80050DFC
#undef D_80078DD4
#undef func_8002CB50
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
void move_object();                             /* extern */
s32 check_enemy_hits(void*);                    /* extern */
M2C_UNK func_80049D90(void*);                   /* extern */

void func_800F2BE0(struct ObjectHeader* arg0) {
    ((M2C_UNK(*)())animate_object)();
    move_object(arg0);
    if (check_enemy_hits(arg0) < 0) {
        func_80049D90(arg0);
        arg0->state = 2;
        return;
    }
    if (is_off_screen(arg0, 0x60, 0x60) == 0) {
        func_8002CCB0(arg0, 0x30, 0x30);
        return;
    }
    arg0->state = 2;
}

#include "../shared/rock_05/func_800F2C60.c"

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();           /* extern */
void animate_object();         /* extern */
M2C_UNK apply_object_motion(); /* extern */
s32 check_enemy_hits(void*);   /* extern */

void func_800F2CC8(void* arg0) {
    s8 temp_v1_2;
    u8 temp_v1;

    ((M2C_UNK(*)())animate_object)();
    temp_v1 = M2C_FIELD(arg0, u8*, 0x95);
    if (temp_v1 < 0x1EU) {
        M2C_FIELD(arg0, u8*, 0x95) = (u8)(temp_v1 + 1);
        return;
    }
    apply_object_motion(arg0);
    if (check_enemy_hits(arg0) < 0) {
        M2C_FIELD(arg0, s8*, 4) = 2;
        return;
    }
    if (M2C_FIELD(arg0, u8*, 0x70) & 8) {
        M2C_FIELD(arg0, s32*, 0x24) = 0;
        M2C_FIELD(arg0, s32*, 0x2C) = 0;
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, s32*, 0x68) = 0;
        set_animation(arg0, 9);
    }
    temp_v1_2 = M2C_FIELD(arg0, s8*, 0x45);
    if (temp_v1_2 == 2) {
        M2C_FIELD(arg0, s8*, 4) = temp_v1_2;
    }
    M2C_FIELD(arg0, s8*, 3) = 1;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();                          /* extern */
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK); /* extern */
void move_object();                             /* extern */
s32 check_enemy_hits(void*);                    /* extern */
M2C_UNK func_80049E50(void*);                   /* extern */

void func_800F2D6C(struct ObjectHeader* arg0) {
    ((M2C_UNK(*)())animate_object)();
    move_object(arg0);
    if (check_enemy_hits(arg0) < 0) {
        func_80049E50(arg0);
    } else {
        if (is_off_screen(arg0, 0x60, 0x60) == 0) {
            func_8002CCB0(arg0, 0x30, 0x30);
            return;
        }
        arg0->on_screen = 0;
    }
    arg0->state = 2;
}

#include "../shared/rock_05/func_800F2DEC.c"

#include "../shared/rock_05/func_800F2E84.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F2F00(void) {
    ZeroObjectState();
}

// clang-format off
INCLUDE_ASM("rock_05/nonmatchings/E9860", func_800F2F20);
// clang-format on
