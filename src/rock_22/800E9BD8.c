// clang-format off
#include "../shared/rock_22/func_800E9BD8.c"

INCLUDE_ASM("rock_22/nonmatchings/E9860", func_800EA03C);
// clang-format on

#define func_800F0CF4 func_800EA39C
#define g_Player g_Player
#include "../shared/rock_07/func_800F0CF4.c"
#undef func_800F0CF4
#undef g_Player

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EA750(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x1C) = 0;
    M2C_FIELD(arg0, s8*, 0x1E) = 0;
    M2C_FIELD(arg0, s32*, 0x14) = 0;
    M2C_FIELD(arg0, s32*, 0x18) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* enemy_slot_alloc();
M2C_UNK func_8003D308(M2C_UNK, u8);

extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_8009728E;
extern u8 D_800FB6F8[];

void func_800EA770(struct X4_PlayerObj* self) {
    struct X4_AnimatedObj* obj;
    s32 i;
    s32 n;
    u8 b;
    struct X4_PlayerObj* pl;

    if (self->character == 0) {
        struct X4_BackgroundObj* bg = background_objects;

        *(s16*)&bg[1].unk40 = -0x1540;
        *(s16*)&bg[1].unk42 = -0x50;
        bg[1].unk4 = 2;
        bg[1].unk3 = 0;
        bg[1].unk4C = 1;
        i = 0;
        do {
            obj = enemy_slot_alloc();
            n = i + 1;
            if (obj != 0) {
                obj->active = 0x41;
                obj->id = 0x1D;
                obj->unk2 = 0xA;
                obj->x_pos.i.hi = n * 0xA0 + 0x1520;
                obj->y_pos.u.hi = self->y_pos.u.hi;
            }
            i = n;
        } while (i < 5);
        self->action = 2;
        func_8003D308(0x14, g_Player.facing);
    } else if (self->character == 1) {
        struct X4_BackgroundObj* bg = background_objects;

        *(s16*)&bg[1].unk40 = -0x17C0;
        *(s16*)&bg[1].unk42 = -0x50;
        bg[1].unk4 = 2;
        bg[1].unk3 = 0;
        bg[1].unk4C = 1;
        i = 0;
        do {
            obj = enemy_slot_alloc();
            n = i + 1;
            if (obj != 0) {
                obj->active = 0x41;
                obj->id = 0x1D;
                obj->unk2 = 0xA;
                obj->x_pos.i.hi = n * 0xB0 + 0x1790;
                obj->y_pos.u.hi = self->y_pos.u.hi;
            }
            i = n;
        } while (i < 5);
        self->action = 3;
    } else if (self->character == 2) {
        struct X4_BackgroundObj* bg = background_objects;

        *(s16*)&bg[1].unk40 = -0x1B70;
        *(s16*)&bg[1].unk42 = -0x50;
        bg[1].unk4 = 2;
        bg[1].unk3 = 0;
        bg[1].unk4C = 1;
        i = 0;
        do {
            obj = enemy_slot_alloc();
            n = i + 1;
            if (obj != 0) {
                obj->active = 0x41;
                obj->id = 0x1D;
                obj->unk2 = 0xA;
                obj->x_pos.i.hi = n * 0xA0 + 0x1B50;
                obj->y_pos.u.hi = self->y_pos.u.hi;
            }
            i = n;
        } while (i < 5);
        self->action = 4;
    } else if (self->character == 10) {
        self->unk60 = 0x7F;
        self->y_pos.u.hi = 0x2F8 - D_8009728E;
        self->unk50 = D_800FB6F8;
        self->action = 5;
    }
    pl = &g_Player;
    self->invincibility_timer = 0;
    b = M2C_FIELD(pl, u8*, 0x14);
    {
        // !FAKE: depin: dropping it breaks the match (163/175)
        register s32 c asm("$2") = 5;
        self->unk16 = c;
    }
    self->x_vel.val = 0;
    self->y_vel.val = 0;
    self->facing = 0;
    self->collision_flags = 0;
    self->input.buttons.held = 0;
    self->input.buttons.previous = 0;
    self->state = 1;
    self->action_phase = 0;
    self->action_timer = 0;
    M2C_FIELD(self, u8*, 0x80) = 0;
    M2C_FIELD(self, u8*, 0x14) = b;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 func_80030ECC();
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"
extern u16 D_800FB700[];
extern void (*D_800FB714[])(struct X4_MainObj*);

#define F81(p) (((u8*)(p))[0x81])

void func_800EAA2C(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if (D_80097174 == 0) {
        D_800FB714[arg0->action](arg0);
        func_80030ECC(arg0);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EAB68(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if (!(D_80097420.frame_counter & 1)) {
        background_objects[1].unk42++;
    }
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if ((s16)background_objects[1].unk42 >= -0x1F) {
        *(s16*)&background_objects[1].unk42 = -0x20;
        arg0->action_phase++;
        play_sound(5, 3, arg0);
        arg0->unk7C = 0;
    }
}

#include "../shared/rock_22/func_800EACFC.c"

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EAE40(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if ((s16)arg0->unk7C++ > 0x3C) {
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        play_sound(5, 1, arg0);
        ((void (*)(s32))start_pad_vibration)(4);
        arg0->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EAF94(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    background_objects[1].unk42++;
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if ((s16)background_objects[1].unk42 >= 0x60) {
        background_objects[1].unk42 = 0x60;
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        arg0->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB104(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    background_objects[1].unk42--;
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if ((s16)background_objects[1].unk42 < -0x1F) {
        *(s16*)&background_objects[1].unk42 = -0x20;
        arg0->unk7C = 0;
        arg0->action_phase++;
        play_sound(5, 3, arg0);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB27C(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if ((s16)arg0->unk7C++ > 0xB4) {
        arg0->unk7C = 0;
        arg0->action_phase++;
        func_8002943C(0x3C, 3, 2);
    }
}
#undef F81

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK start_pad_vibration(M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB3B8(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if ((s16)arg0->unk7C++ >= 0x3D) {
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        arg0->action_phase = 5;
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB4FC(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if (!(D_80097420.frame_counter & 1)) {
        background_objects[1].unk42++;
    }
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if ((s16)background_objects[1].unk42 >= -0x1F) {
        *(s16*)&background_objects[1].unk42 = -0x20;
        arg0->unk7C = 0;
        arg0->action_phase++;
        play_sound(5, 3, arg0);
    }
}

#define func_800EACFC func_800EB690
#define D_80097420 D_80097420
#include "../shared/rock_22/func_800EACFC.c"
#undef func_800EACFC
#undef D_80097420

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB7D4(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    if ((s16)arg0->unk7C++ > 0x3C) {
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        arg0->action_phase++;
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];
extern u16 D_800FB700[];

#define F81(p) (((u8*)(p))[0x81])

void func_800EB91C(struct X4_MainObj* arg0) {
    u32 t = D_80097420.frame_counter;

    if (t == t / 10 * 10) {
        F81(arg0) = (F81(arg0) + 1) & 3;
        if (arg0->unk2 == 0) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1540;
        } else if (arg0->unk2 == 1) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x17C0;
        } else if (arg0->unk2 == 2) {
            background_objects[1].unk40 = D_800FB700[F81(arg0)] - 0x1B70;
        }
        background_objects[1].unk4C = 1;
    }
    background_objects[1].unk42++;
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if ((s16)background_objects[1].unk42 >= 0xE0) {
        background_objects[1].unk42 = 0xE0;
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        arg0->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

void func_800EBA8C(struct X4_MainObj* arg0) {
    struct X4_PlayerObj* pl = &g_Player;
    struct X4_BackgroundObj* bg = background_objects;

    if (pl->y_pos.i.hi < bg[0].unk2A - 0x10) {
        pl->y_pos.i.hi = bg[0].unk2A - 0x10;
    }
    if (bg[0].unk2A >= 0x1B1) {
        if (!(D_80097420.frame_counter & 1)) {
            bg[1].unk42++;
        }
        if (!(D_80097420.frame_counter & 3)) {
            bg[0].unk2A--;
            bg[0].unk28--;
        }
    } else if (!(D_80097420.frame_counter & 3)) {
        if ((s16)bg[1].unk42 < 0x1E0) {
            bg[1].unk42++;
        }
        bg[0].unk2A--;
        bg[0].unk28--;
    }
    if (--arg0->unk7E == 0) {
        func_8002943C(0xA, 2, 2);
        arg0->unk7E = 0xA;
    }
    if (background_objects[0].unk2A <= 0) {
        background_objects[0].unk2A = 0;
        background_objects[0].unk28 = 0;
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        play_sound(5, 3, arg0);
        arg0->action_phase++;
    }
}

#define func_80048DC8 func_800EBBF8
#define D_80077BC0 D_800FB708
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800EBC44(void) {
    ZeroObjectState();
}

#include "common.h"

void func_800EBC64(void) {
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

s32 play_sound();
extern s16 D_800970AA;
extern void (*D_800FB72C[])(void*);

void func_800EBC6C(s8* arg0) {
    D_800FB72C[arg0[6]](arg0);
    if (D_800970AA >= 0x1681) {
        arg0[4] = 2;
        play_sound(5, 3, arg0);
        D_8009724F = 0;
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EBCE4(void* arg0) {
    if (D_800970A5 == 0x14) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();

void func_800EBD14(u8* arg0) {
    s16 t;

    t = (*(s16*)(arg0 + 0x7C))++;
    if (t >= 0x65) {
        D_8009724F = 1;
        *(u16*)(arg0 + 0x7C) = 0;
        *(u16*)(arg0 + 0x7E) = 1;
        ((void (*)(s32, s32, void*))play_sound)(5, 1, arg0);
        ((void (*)(s32))start_pad_vibration)(4);
        arg0[6]++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_8003D308(M2C_UNK, u8);

extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern void (*D_800FB750[])(struct X4_MainObj*);

void func_800EBD94(struct X4_MainObj* arg0) {
    struct X4_PlayerObj* pl;

    D_800FB750[arg0->action_phase](arg0);
    if (M2C_FIELD(arg0, s8*, 0x80) == 0) {
        if (g_Player.x_pos.i.hi >= 0x1AF1) {
            M2C_FIELD(arg0, s8*, 0x80) = 1;
            background_objects[0].unk2E -= 0x10;
        }
    }
    pl = &g_Player;
    if (pl->x_pos.i.hi >= 0x1B41 && pl->y_pos.i.hi >= 0x241 &&
        arg0->action_phase < 9) {
        arg0->action_phase = 9;
        arg0->unk7C = 0;
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
        func_8003D308(0x14, pl->facing);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_8003D308(M2C_UNK, u8);
extern struct X4_PlayerObj g_Player;

void func_800EBE94(struct X4_MainObj* arg0) {
    if (g_Player.x_pos.i.hi >= 0x17F1) {
        D_8009721E = 0x17C0;
        func_8003D308(0x14, g_Player.facing);
        arg0->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];

void func_800EBEF4(struct X4_MainObj* arg0) {
    if ((D_800970A5 == 0x14) &&
        (background_objects[0].unk26 == background_objects[0].unk1E)) {
        background_objects[1].unk3 = 1;
        arg0->unk7C = 0;
        arg0->unk7E = 0xA;
        arg0->action_phase++;
        play_sound(5, 1, arg0);
        ((void (*)(s32))start_pad_vibration)(4);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

void func_800EBF6C(void* arg0) {
    s32 temp_v0;

    if (!(D_80097420.frame_counter & 1)) {
        background_objects[1].unk42 = background_objects[1].unk42 - 1;
    }
    temp_v0 = M2C_FIELD(arg0, u16*, 0x7E) - 1;
    M2C_FIELD(arg0, u16*, 0x7E) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        func_8002943C(0xA, 2, 2);
        M2C_FIELD(arg0, u16*, 0x7E) = 0xA;
    }
    if ((s16)background_objects[1].unk42 < -0x1F) {
        *(s16*)&background_objects[1].unk42 = -0x20;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
        play_sound(5, 3, arg0);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800EC02C(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0xB5) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        func_8002943C(0x3C, 3, 2);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */

void func_800EC084(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0x3D) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, s16*, 0x7E) = 0xA;
        M2C_FIELD(arg0, s8*, 6) = 5;
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8003D330();
extern struct X4_BackgroundObj background_objects[3];

void func_800EC0E8(struct X4_MainObj* arg0) {
    if ((s16)background_objects[1].unk42 >= -0x4F) {
        background_objects[1].unk42--;
        if (arg0->unk7C == 0) {
            func_8002943C(0xA, 2, 2);
            arg0->unk7C = 0xA;
        } else {
            arg0->unk7C--;
        }
        return;
    }
    play_sound(5, 3, arg0);
    func_8003D330();
    background_objects[0].unk26 = 0x1AD0;
    background_objects[0].unk24 = 0x1CC0;
    background_objects[1].unk3 = 0;
    background_objects[0].unk2E += 0x10;
    arg0->state = 2;
}

#define func_8003744C func_800EC1A4
#define D_80073C1C D_800FB778
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#include "mmx6/x4.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D308(M2C_UNK, u8);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

void func_800EC1E0(void* arg0) {
    if (g_Player.x_pos.i.hi >= 0x1C21) {
        background_objects[0].unk26 = 0x1B70;
        background_objects[0].unk2A = 0x1E0;
        background_objects[0].unk28 = 0x1E0;
        func_8003D308(0x14, g_Player.facing);
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */

void func_800EC250(void* arg0) {
    if (D_800970A5 == 0x14) {
        D_8009724F = 1;
        M2C_FIELD(arg0, s16*, 0x7C) = 0;
        M2C_FIELD(arg0, s16*, 0x7E) = 0xA;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

void func_800EC2B4(void* arg0) {
    if (!(D_80097420.frame_counter & 1)) {
        struct X4_BackgroundObj* bg = background_objects;
        M2C_FIELD(bg, u16*, 0x96) = M2C_FIELD(bg, u16*, 0x96) + 1;
    }
    M2C_FIELD(arg0, s16*, 0x7E) = M2C_FIELD(arg0, s16*, 0x7E) - 1;
    if (M2C_FIELD(arg0, s16*, 0x7E) == 0) {
        func_8002943C(0xA, 2, 2);
        M2C_FIELD(arg0, s16*, 0x7E) = 0xA;
    }
    {
        struct X4_BackgroundObj* bg = background_objects;
        if (M2C_FIELD(bg, s16*, 0x96) >= -0x1F) {
            play_sound(5, 3, arg0);
            M2C_FIELD(bg, s16*, 0x96) = -0x20;
            M2C_FIELD(arg0, s16*, 0x7C) = 0;
            M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
        }
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8003D330();                          /* extern */

void func_800EC370(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0x3D) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        func_8002943C(0x3C, 3, 2);
        func_8003D330();
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK); /* extern */
s32 play_sound();                     /* extern */

void func_800EC3D0(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0x3D) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, s16*, 0x7E) = 0xA;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        play_sound(5, 1, arg0);
        start_pad_vibration(4);
    }
}

#include "common.h"

void func_800EC438(void) {
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800EC440(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0xB5) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        func_8002943C(0x3C, 3, 2);
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC498(void* arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16*, 0x7C);
    M2C_FIELD(arg0, u16*, 0x7C) = (u16)(temp_v0 + 1);
    if ((s16)temp_v0 >= 0x3D) {
        M2C_FIELD(arg0, u16*, 0x7C) = 0U;
        M2C_FIELD(arg0, s16*, 0x7E) = 0xA;
        M2C_FIELD(arg0, s8*, 6) = 5;
    }
}
