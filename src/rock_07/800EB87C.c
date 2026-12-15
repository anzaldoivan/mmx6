#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
extern struct X4_BackgroundObj background_objects[3];

void func_800EB87C(void* arg0) {
    struct X4_BackgroundObj* bg = background_objects;

    bg[1].y_pos.u.hi -= 8;
    if (bg[1].y_pos.i.hi < 0x339) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x44, arg0);
        ((void (*)(s32))start_pad_vibration)(5);
        ((void (*)(s32, s32, s32))func_80029478)(6, 0xA, 2);
        bg[1].y_pos.i.hi = 0x338;
        M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();                                 /* extern */
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void func_800EB910(void* arg0) {
    if (!(M2C_FIELD(arg0, s16*, 0x7C) & 7)) {
        func_80029478(6, (s8)((M2C_FIELD(arg0, s16*, 0x7C) / 30) + 1), 2);
    }
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        play_sound(2, 0x43, arg0);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"

extern struct X4_BackgroundObj background_objects[3];

void func_800EB9B8(u8* arg0) {
    s32 t;

    t = background_objects[1].y_pos.u.hi + 8;
    background_objects[1].y_pos.u.hi = t;
    if ((s16)t >= 0x368) {
        background_objects[1].y_pos.u.hi = 0x368;
        *(s16*)(arg0 + 0x7E) = 3;
        arg0[6] = arg0[6] + 1;
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();        /* extern */
M2C_UNK func_8003D330(); /* extern */
M2C_UNK func_800EA860(void*);

void func_800EBA04(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7E) == 0) {
        play_sound(0, 0xE, 0);
        M2C_FIELD(arg0, s16*, 0x7E) = 3;
    }
    if (++M2C_FIELD(arg0, s8*, 0x5C) == 0x30) {
        func_8003D330();
        func_800EA860(arg0);
    }
}

#define func_8003744C func_800EBA84
#define D_80073C1C D_800F86F4
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EBAC0(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

// clang-format off
#define func_80042214 func_800EBAD8
#define func_800429D4 func_800EA860
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#include "common.h"
#include "mmx6/globals.h"

extern void (*D_800F86FC[])(s8*);

void func_800EBB14(s8* arg0) {
    if (D_80097180 != 2 || arg0[6] < 2) {
        D_800F86FC[arg0[6]](arg0);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EBB78(void* arg0) {
    play_sound(2, 0x45, arg0);
    M2C_FIELD(arg0, s8*, 0x90) = 1;
    M2C_FIELD(arg0, s16*, 0x7C) = 0x14;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#define func_80041FB0 func_800EBBC4
#include "../shared/main/func_80041FB0.c"
#undef func_80041FB0

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];

void func_800EBBF8(struct X4_MainObj* arg0) {
    background_objects[1].y_pos.val += 0xFFFF3334;
    if (background_objects[1].y_pos.i.hi < 0x321) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x44, arg0);
        ((void (*)(s32))start_pad_vibration)(5);
        background_objects[1].y_pos.i.hi = 0x320;
        arg0->unk7C = 0x3C;
        arg0->action_phase++;
    }
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 random_byte();

void func_800EBC80(void* arg0) {
    s16 n;

    if (!(M2C_FIELD(arg0, u16*, 0x7C) & 3)) {
        func_80029478(2, (random_byte() & 3) + 1, 2);
    }
    n = --M2C_FIELD(arg0, u16*, 0x7C);
    if (n == 0) {
        play_sound(2, 0x43, arg0);
        M2C_FIELD(arg0, u16*, 0x7C) = 0x1E;
        M2C_FIELD(arg0, u8*, 6) += 1;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */
extern struct X4_BackgroundObj background_objects[3];

void func_800EBD0C(void* arg0) {
    struct X4_BackgroundObj* bg = background_objects;

    M2C_FIELD(bg, s32*, 0x60) = (s32)(M2C_FIELD(bg, s32*, 0x60) + 0x18000);
    if (M2C_FIELD(bg, s16*, 0x62) >= 0x368) {
        M2C_FIELD(bg, s16*, 0x62) = 0x368;
        play_sound(2, 0x45, arg0);
        M2C_FIELD(arg0, u8*, 0x90) = 0;
        M2C_FIELD(arg0, s16*, 0x7C) = 0x14;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

// clang-format off
#define func_80042214 func_800EBD88
#define func_800429D4 func_800EA860
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800EBDC4
#define D_80073C1C D_800F8714
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EBE00(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x7E) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

s32 random_byte();

void func_800EBE14(u8* arg0) {
    s32 r;

    r = random_byte();
    arg0[6]++;
    *(s16*)(arg0 + 0x7C) = r % 40 + 50;
}

#include "common.h"
#define M2C_UNK s32

void func_800EAA2C();

#define F7_U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F7_S16(p, o) (*(s16*)((u8*)(p) + (o)))

void func_800EBE78(void* arg0) {
    if (--F7_S16(arg0, 0x7C) == 0) {
        func_800EAA2C(arg0, 0);
        if (++F7_S16(arg0, 0x7E) < 4) {
            F7_U8(arg0, 6)--;
        } else {
            F7_U8(arg0, 6)++;
        }
    }
}

#include "common.h"

#define M2C_UNK s32

M2C_UNK func_800EA860(void*); /* extern */

void func_800EBEFC(void* arg0) {
    func_800EA860(arg0);
}

#define func_8003744C func_800EBF1C
#define D_80073C1C D_800F8724
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EBF58(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x82) = 0xA0;
    M2C_FIELD(arg0, s16*, 0x86) = -0x40;
    play_sound(2, 0x45, arg0);
    M2C_FIELD(arg0, s8*, 0x8F) = 2;
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, s16*, 0x7E) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EBFB8(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, 0x38, 2) != 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC000(void* arg0) {
    s32 temp_v0;

    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        if (D_800970A2 == 0) {
            if (D_800CCF38 >= 2) {
                temp_v0 = M2C_FIELD(arg0, u16*, 0x7E) + 1;
                M2C_FIELD(arg0, u16*, 0x7E) = temp_v0;
                temp_v0 = (s16)temp_v0 < 3;
            } else {
                temp_v0 = M2C_FIELD(arg0, u16*, 0x7E) + 1;
                M2C_FIELD(arg0, u16*, 0x7E) = temp_v0;
                temp_v0 = (s16)temp_v0 < 2;
            }
        } else {
            temp_v0 = M2C_FIELD(arg0, u16*, 0x7E) + 1;
            M2C_FIELD(arg0, u16*, 0x7E) = temp_v0;
            temp_v0 = (s16)temp_v0 < 4;
        }
        if (temp_v0 != 0) {
            M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) - 1);
            return;
        }
        M2C_FIELD(arg0, u8*, 0x91) = 1;
        play_sound(2, 0x45, arg0);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800EA860(void*);             /* extern */
s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EC0F0(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, -0x40, 2) != 0) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 0x91) = 0;
        M2C_FIELD(arg0, s8*, 0x8F) = 0;
        func_800EA860(arg0);
    }
}

#define func_8003744C func_800EC138
#define D_80073C1C D_800F8738
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC174(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x82) = 0x30;
    M2C_FIELD(arg0, s16*, 0x86) = -0x40;
    play_sound(2, 0x45, arg0);
    M2C_FIELD(arg0, s8*, 0x8F) = 2;
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EC1D0(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, 0x38, 2) != 0) {
        M2C_FIELD(arg0, s8*, 7) = 4;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC218(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC240(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x80) = (s32)(M2C_FIELD(arg0, s32*, 0x80) + 0x18000);
    if (M2C_FIELD(arg0, s16*, 0x82) >= 0xD0) {
        play_sound(2, 0x48, arg0);
        M2C_FIELD(arg0, s16*, 0x82) = 0xD0;
        M2C_FIELD(arg0, s8*, 7) = 4;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC2B0(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0x5A;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC2D8(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, s8*, 0x91) = 1;
        play_sound(2, 0x45, arg0);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800EA860(void*);             /* extern */
s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EC338(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, -0x40, 2) != 0) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 0x91) = 0;
        M2C_FIELD(arg0, s8*, 0x8F) = 0;
        func_800EA860(arg0);
    }
}

#define func_8003744C func_800EC380
#define D_80073C1C D_800F8754
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC3BC(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x82) = 0xA0;
    M2C_FIELD(arg0, s16*, 0x86) = -0x40;
    play_sound(2, 0x45, arg0);
    M2C_FIELD(arg0, s8*, 0x8F) = 2;
    M2C_FIELD(arg0, s8*, 3) = 1;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EC418(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, 0x38, 2) != 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"
#include "mmx6/x4.h"

extern struct X4_PlayerObj g_Player;

void func_800EC460(struct X4_PlayerObj* arg0) {
    if (arg0->x_pos.i.hi < g_Player.x_pos.i.hi) {
        arg0->action_timer = 6;
    } else if (arg0->y_pos.i.hi < g_Player.y_pos.i.hi) {
        arg0->action_timer = 7;
    } else {
        arg0->action_timer = 5;
    }
    arg0->action_phase++;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC4B4(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 7) == 0) {
        M2C_FIELD(arg0, s8*, 0x91) = 1;
        play_sound(2, 0x45, arg0);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800EA860(void*);             /* extern */
s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800EC508(void* arg0) {
    if (func_800ECD7C(arg0 + 0x86, -0x40, 2) != 0) {
        M2C_FIELD(arg0, s8*, 0x91) = 0;
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 0x8F) = 0;
        func_800EA860(arg0);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */
extern void (*D_800F8768[])(void*);

void func_800EC550(void* arg0) {
    D_800F8768[M2C_FIELD(arg0, s8*, 6)](arg0);
    M2C_FIELD(arg0, s8*, 0x90) = 2;
    func_800ECD7C(arg0 + 0x86, -0x40, 4);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK start_pad_vibration(M2C_UNK);
s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];

void func_800EC5AC(void* arg0) {
    struct X4_BackgroundObj* bg;

    if (D_80097180 != 2) {
        bg = background_objects;
        bg[1].y_pos.val += 0xFFFC0000;
        if (bg[1].y_pos.i.hi < 0x309) {
            ((void (*)(s32, s32, void*))play_sound)(2, 0x44, arg0);
            ((void (*)(s32))start_pad_vibration)(5);
            bg[1].y_pos.i.hi = 0x308;
            M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
            M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        }
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_80029478(M2C_UNK, M2C_UNK, M2C_UNK);
s32 random_byte();

void func_800EC640(void* arg0) {
    if (!(M2C_FIELD(arg0, u16*, 0x7C) & 7)) {
        func_80029478(6, (random_byte() & 3) | 4, 2);
    }
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

void func_800EC6BC(void) {
}

#define func_8003744C func_800EC6C4
#define D_80073C1C D_800F8784
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SB(p, o) M2C_FIELD(p, s8*, o)
#define B(p, o) M2C_FIELD(p, u8*, o)

s32 set_animation();

void func_800EC700(void* arg0) {
    s32 cur;
    // !FAKE: retail holds the compare constant in the first return register
    register s32 want asm("$2");
    s8 temp_s0;

    temp_s0 = SB(M2C_FIELD(arg0, void**, 0x80), 7);
    if (temp_s0 == 0) {
        return;
    }
    switch (temp_s0) {
    case 1:
        cur = SB(arg0, 2);
        want = 0x20;
        // !FAKE: shared compare block reached from cases 1-3
        goto block_11;
    case 2:
        cur = SB(arg0, 2);
        want = 0x21;
        // !FAKE: shared compare block reached from cases 1-3
        goto block_11;
    case 3:
        cur = SB(arg0, 2);
        want = 0x22;
    // !FAKE: shared compare block reached from cases 1-3
    block_11:
        if (cur == want) {
            set_animation(arg0, 4);
            {
                // !FAKE: retail increments the byte in the first return register
                register s32 n asm("$2") = B(arg0, 6) + 1;
                B(arg0, 6) = n;
            }
        }
        break;
    case 4:
        if (SB(arg0, 2) == 0x22) {
            set_animation(arg0, 2);
            SB(arg0, 6) = temp_s0;
        }
        break;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC7DC(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x7C) = 0x32;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#include "mmx6/globals.h"
#define M2C_UNK s32

void func_800EAA2C();

#define F7_S8(p, o) (*(s8*)((u8*)(p) + (o)))
#define F7_U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F7_S16(p, o) (*(s16*)((u8*)(p) + (o)))

void func_800EC7F4(void* arg0) {
    if (--F7_S16(arg0, 0x7C) == 0) {
        if (D_800970A2 == 0) {
            switch (F7_S8(arg0, 2)) {
            case 32:
                func_800EAA2C(arg0, 0x10);
                break;
            case 33:
                func_800EAA2C(arg0, 0x11);
                break;
            case 34:
                func_800EAA2C(arg0, 0x12);
                break;
            }
        } else {
            switch (F7_S8(arg0, 2)) {
            case 32:
                func_800EAA2C(arg0, 0x20);
                break;
            case 33:
                func_800EAA2C(arg0, 0x21);
                break;
            case 34:
                func_800EAA2C(arg0, 0x22);
                break;
            }
        }
        F7_U8(arg0, 6)++;
    }
}

#undef F7_S8
#undef F7_U8
#undef F7_S16

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define B(p, o) M2C_FIELD(p, u8*, o)
#define W(p, o) M2C_FIELD(p, s32*, o)

s32 set_animation();

void func_800EC928(void* arg0) {
    ((void (*)(void*, s32))set_animation)(arg0, 1);
    B(W(arg0, 0x80), 0x7) = 0;
    B(arg0, 0x6) = 0;
}

#include "common.h"
#include "mmx6/rock_07.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */

void func_800EC95C(void* arg0) {
    s8 temp_v1 = M2C_FIELD(arg0, s8*, 0x45);
    void* temp_a0 = M2C_FIELD(arg0, void**, 0x80);

    if (temp_v1 == 1) {
        M2C_FIELD(arg0, void**, 0x50) = D_800F79D0 + 0xB60;
        M2C_FIELD(arg0, u8*, 0x60) = 8;
        M2C_FIELD(temp_a0, u8*, 7) = 0;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    } else if (temp_v1 == 2) {
        play_sound(2, 0x46, arg0);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();    /* extern */
s32 set_animation(); /* extern */

void func_800EC9C8(void* arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void**, 0x80), s8*, 0x7) == 4) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x47, arg0);
        ((void (*)(void*, s32))set_animation)(arg0, 3);
        M2C_FIELD(arg0, u8*, 0x6)++;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

void func_800ECA28(void* arg0) {
    s8* p;

    p = M2C_FIELD(arg0, s8**, 0x80);
    if (M2C_FIELD(arg0, s8*, 0x45) == 1) {
        set_animation(arg0, 1);
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, s8*, 0x60) = 0;
        p[7] = 0;
        M2C_FIELD(arg0, s8*, 6) = 0;
    }
}

#define func_8003744C func_800ECA7C
#define D_80073C1C D_800F87A0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32

s32 set_animation();

void func_800ECAB8(u8* arg0) {
    s8 t = *(s8*)(*(u8**)(arg0 + 0x80) + 7);

    if (t == 0) {
        return;
    }
    switch (t) {
    case 5:
        if (*(s8*)(arg0 + 2) == 0x10) {
            ((void (*)(void*, s32))set_animation)(arg0, 6);
            arg0[6]++;
        }
        break;
    case 6:
        if (*(s8*)(arg0 + 2) == 0x11) {
            ((void (*)(void*, s32))set_animation)(arg0, 6);
            arg0[6]++;
        }
        break;
    case 7:
        if (*(s8*)(arg0 + 2) == 0x12) {
            ((void (*)(void*, s32))set_animation)(arg0, 6);
            arg0[6]++;
        }
        break;
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound(); /* extern */
void func_800EAA2C();

void func_800ECB64(void* arg0) {
    s8 t = M2C_FIELD(arg0, s8*, 0x45);

    if (t == 1) {
        M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        func_800EAA2C(arg0, 0x30);
    } else if (t == 2) {
        play_sound(2, 0x49, arg0);
    }
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation(); /* extern */

void func_800ECBC4(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 7);
        M2C_FIELD(arg0, u8*, 0x6)++;
    }
}

#include "common.h"

void func_800ECC18(u8* arg0) {
    u8* p = *(u8**)(arg0 + 0x80);
    if (*(s8*)(arg0 + 0x45) == 1) {
        p[7] = 0;
        arg0[6] = 0;
    }
}

#include "common.h"

void func_800ECC3C(void) {
}

#include "common.h"
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* func_8002BCCC(void*, s32);

void func_800ECC44(void* arg0, s32 arg1) {
    void* p;
    u8 b = arg1;

    p = func_8002BCCC(arg0, 0);
    if (p != 0) {
        M2C_FIELD(p, u8*, 0) = 0x41;
        M2C_FIELD(p, u8*, 1) = 0x10;
        M2C_FIELD(p, u8*, 0x15) = 0;
        M2C_FIELD(p, u8*, 2) = b;
        M2C_FIELD(p, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(p, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(p, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(p, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        {
            s32 t = M2C_FIELD(arg0, u8*, 0x14);
            M2C_FIELD(p, void**, 0x80) = arg0;
            M2C_FIELD(p, u8*, 0x14) = t;
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* alloc_class4_slot();

void func_800ECCD8(void* arg0, s32 arg1) {
    void* e;
    u8 b = arg1;
    s32 y;

    e = alloc_class4_slot();
    if (e != 0) {
        M2C_FIELD(e, u8*, 0) = 0x41;
        M2C_FIELD(e, u8*, 1) = 0xA;
        M2C_FIELD(e, u8*, 2) = b;
        M2C_FIELD(e, s32*, 8) = M2C_FIELD(arg0, s16*, 0xA);
        y = M2C_FIELD(arg0, s16*, 0xE);
        M2C_FIELD(e, void**, 0x7C) = arg0;
        M2C_FIELD(e, s32*, 0xC) = y;
        M2C_FIELD(e, u16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(e, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(e, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(e, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        M2C_FIELD(e, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
    }
}

#include "common.h"
#define M2C_UNK s32

s32 func_800ECD7C(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s16* p = (s16*)arg0;
    s16 tgt = arg1;
    s16 step = arg2;
    s32 d;

    d = *p - tgt;
    if (d >= 0 ? (d <= step) : (tgt - *p <= step)) {
        *p = tgt;
        return 1;
    }
    if (tgt < *p) {
        *p -= step;
    } else if (*p < tgt) {
        *p += step;
    }
    return 0;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();      /* extern */
s32 ZeroObjectState(); /* extern */

void func_800ECDF8(void* arg0) {
    if ((M2C_FIELD(arg0, s8*, 2) & 0xF0) == 0x30) {
        play_sound(2, 0x14, arg0);
    }
    ZeroObjectState(arg0);
}

#define func_80041AB8 func_800ECE40
#define D_80075FD8 D_800F8878
#define FAMILY_FIELD 7
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

s32 play_sound();
M2C_UNK apply_object_motion();
M2C_UNK func_8002EE10(void*);

void func_800ECE7C(struct X4_PlayerObj* self) {
    ((void (*)(void*))apply_object_motion)(self);
    if (self->y_vel.val <= -0x40000) {
        self->y_vel.val = -0x40000;
    }
    if (self->collision_flags != 0 ||
        (func_8002EE10(self), self->collision_flags != 0)) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x4D, self);
        self->x_vel.val = -0x10000;
        self->y_vel.val = 0x15555;
        self->collision_flags = 0;
        self->gravity = 0xB60;
        self->action_timer++;
        apply_object_motion(self);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();
M2C_UNK apply_object_motion();
M2C_UNK func_8002EE10(void*);

void func_800ECF20(struct X4_PlayerObj* self) {
    ((void (*)(void*))apply_object_motion)(self);
    if (self->collision_flags != 0 ||
        (func_8002EE10(self), self->collision_flags != 0)) {
        ((void (*)(s32, s32, void*))play_sound)(2, 0x4D, self);
        self->x_vel.val = -0x10000;
        self->attack_pose_timer = 1;
        self->y_vel.val = 0;
        M2C_FIELD(self, s16*, 0x88) = 0x3C;
        self->action_timer++;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void move_object();

void func_800ECFA0(void* arg0) {
    ((void (*)(void*))move_object)(arg0);
    if (--M2C_FIELD(arg0, s16*, 0x88) == 0) {
        M2C_FIELD(arg0, u8*, 7) += 1;
    }
}

#include "common.h"
#define M2C_UNK s32

M2C_UNK func_80049E50(void*);
extern s32 D_800F8848;

void func_800ECFF0(u8* arg0) {
    *(s32**)(arg0 + 0x50) = &D_800F8848;
    ((void (*)(void*))func_80049E50)(arg0);
    arg0[0x92] = 1;
    *(s16*)(arg0 + 0x88) = 0x1E;
    arg0[7] = arg0[7] + 1;
}

#include "common.h"

void func_800ED03C(u8* arg0) {
    if (--*(s16*)(arg0 + 0x88) == 0) {
        arg0[4] = 2;
    }
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002EE10(void*);
M2C_UNK func_80049D90(void*);
extern void (*D_800F888C[])(void*);

void func_800ED064(void* arg0) {
    D_800F888C[M2C_FIELD(arg0, s8*, 7)](arg0);
    if (M2C_FIELD(arg0, u8*, 0x70) == 0) {
        func_8002EE10(arg0);
        if (M2C_FIELD(arg0, u8*, 0x70) == 0) {
            return;
        }
    }
    if (M2C_FIELD(arg0, s32*, 0x24) < 0) {
        func_80049D90(arg0);
    }
    M2C_FIELD(arg0, u8*, 4) = 2;
}

#include "common.h"
#define M2C_UNK s32

void move_object();

void func_800ED0F0(u8* arg0) {
    ((void (*)(void*))move_object)(arg0);
    arg0[7] = arg0[7] + 1;
}

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800ED120(void) {
    move_object();
}

#define func_80041AB8 func_800ED140
#define D_80075FD8 D_800F8894
#define FAMILY_FIELD 7
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"

#define M2C_UNK s32

void move_object(); /* extern */

void func_800ED17C(void) {
    move_object();
}

#define func_80041AB8 func_800ED19C
#define D_80075FD8 D_800F889C
#define FAMILY_FIELD 7
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8
#undef FAMILY_FIELD

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED1D8(void* arg0) {
    void* parent;
    s32 v;

    parent = M2C_FIELD(arg0, void**, 0x7C);
    if (M2C_FIELD(arg0, u8*, 0x15) == 0) {
        M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(parent, s16*, 0xA) - 0xA4;
    } else {
        M2C_FIELD(arg0, s16*, 0xA) = M2C_FIELD(parent, s16*, 0xA) + 0xA4;
    }
    M2C_FIELD(arg0, u8*, 0x3) = 1;
    v = M2C_FIELD(arg0, s8*, 0x45) * 0x10;
    M2C_FIELD(arg0, s8*, 0x8C) = 0x7F - v;
    M2C_FIELD(arg0, s8*, 0x8E) = v;
    if (M2C_FIELD(arg0, s32*, 0x84) != M2C_FIELD(parent, s8*, 0x6)) {
        M2C_FIELD(arg0, s32*, 0x50) = 0;
        M2C_FIELD(arg0, u8*, 0x3) = 0;
        M2C_FIELD(arg0, u8*, 0x7) = M2C_FIELD(arg0, u8*, 0x7) + 1;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED258(struct ObjectHeader* arg0) {
    arg0->state = 2;
}

#include "common.h"
#include "mmx6/rock_07.h"

#define M2C_UNK s32

s32 ZeroObjectState();
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK);

void func_800ED264(u8* arg0) {
    s8 state;
    s16* t;

    state = arg0[5];
    if (state == 0) {
        if (!(*(s8*)(arg0 + 2) & 0xF0)) {
            s32 next;
            // !FAKE: pin keeps the constants in the first return register
            register s32 k asm("$2");

            func_800477E4(4, (M2C_UNK*)(D_800F79D0 + 0xCB8), arg0);
            next = arg0[5];
            k = 0x3C;
            *(s16*)(arg0 + 0x88) = k;
            k = 5;
            *(s16*)(arg0 + 0x8A) = k;
            arg0[5] = next + 1;
            return;
        }
        arg0[5] = 2;
    } else if (state == 1) {
        t = (s16*)(arg0 + 0x7C);
        if ((t[6] = *(s16*)(arg0 + 0x88) - 1) == 0) {
            arg0[5]++;
            return;
        }
        if ((t[7] = *(s16*)(arg0 + 0x8A) - 1) == 0) {
            func_80049EBC(arg0, 1, 0x10, 0x40);
            *(s16*)(arg0 + 0x8A) = 5;
        }
    } else if (state == 2) {
        ZeroObjectState(arg0);
    }
}

#define func_8003744C func_800ED364
#define D_80073C1C D_800F88D8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800ECD7C(s32, M2C_UNK, M2C_UNK); /* extern */

void func_800ED3A0(void* arg0) {
    M2C_FIELD(arg0, u8*, 3) = 1;
    switch (M2C_FIELD(M2C_FIELD(arg0, void**, 0x7C), s8*, 0x90)) {
    case 0:
        func_800ECD7C(arg0 + 0x86, 0x40, 2);
        break;
    case 1:
        func_800ECD7C(arg0 + 0x86, -0x40, 2);
        break;
    case 2:
        func_800ECD7C(arg0 + 0x86, -0x40, 4);
        break;
    }
}

#include "common.h"

void func_800ED42C(void) {
}

#define func_8003744C func_800ED434
#define D_80073C1C D_800F88E0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800ED470(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

void func_800ED484(void) {
}

#include "common.h"

void func_800ED48C(void) {
}

#define func_80041AB8 func_800ED494
#define D_80075FD8 D_800F88C0
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/psyq_api.h"

s32 func_80028078(s32, s32, u32);
extern u16 D_800F8C08[][2];
extern X4_RECT D_800F981C[];

#define SCR_08 (*(u16(**)[16][16])0x1F800008)
#define TILE(fld, dx, dy)                                                      \
    {                                                                          \
        s32 x, y, v, c, rw;                                                    \
        u16 t;                                                                 \
        x = D_800F8C08[i][0] + (dx);                                           \
        y = D_800F8C08[i][1] + (dy);                                           \
        v = func_80028078(0, x / 256, y / 256) & 0xFF;                         \
        c = (x & 0xF0) / 16;                                                   \
        rw = (y & 0xF0) / 16;                                                  \
        t = SCR_08[v][rw][c] & 0x3FFF;                                         \
        D_800F981C[i].fld = t;                                                 \
    }

#include "../shared/rock_07/func_800ED4D0.c"

#include "common.h"
#include "mmx6/psyq_api.h"

#include "mmx6/state.h"
#include "mmx6/globals.h"
extern X4_RECT D_800F981C[];

#define SCR_0C (*(s32**)0x1F80000C)
#define ROW(n) ((u16*)((u8*)D_800F981C + ((n) << 3)))

#include "../shared/rock_07/func_800ED764.c"

#include "common.h"
#include "mmx6/x4.h"

s32 func_80027BA0();
extern struct X4_BackgroundObj background_objects[3];
extern s16 D_800F88E8[][4];
extern u16 D_800F8988[][8][2];
extern u16 D_800F985C;

void func_800ED8AC(void) {
    u16 buf[4];
    s32 i;

    i = 0;
    D_800F985C &= 7;
    do {
        buf[0] = D_800F8988[i][(s16)D_800F985C][0];
        buf[1] = D_800F8988[i][(s16)D_800F985C][1];
        buf[2] = D_800F88E8[i][2];
        buf[3] = D_800F88E8[i][3];
        ((void (*)(s32, s32, s32, u8*))func_80027BA0)(
            0, D_800F88E8[i][0], D_800F88E8[i][1], (u8*)buf);
        i++;
    } while (i < 20);
    background_objects[0].unk4C = 1;
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 play_sound();
s32 ZeroObjectState();
u8 func_80030234(struct X4_PlayerObj*, s16, s16);
void func_800ED4D0(void);
void func_800ED764(void);
void func_800ED8AC(void);
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];
extern struct X4_EngineObj g_playthrough_state;
extern u16 D_800F985C;

#define PL_14C (*(s16*)((u8*)&g_Player + 0x14C))

void func_800ED998(s8* arg0) {
    s8 temp_s1;

    if (arg0[4] == 0) {
        D_800F985C = D_800E3142;
        func_800ED4D0();
        func_800ED8AC();
        arg0[4]++;
    }
    if (g_Player.nova_strike_active != 2) {
        temp_s1 = g_Player.state;
        if (temp_s1 == 1 && g_Player.hp != 0) {
            if (g_Player.action == 0x14) {
                if (arg0[0x14] != 0) {
                    play_sound(5, 3, 0);
                    arg0[0x14] = 0;
                }
            } else if (g_Player.action != 0 && g_Player.action != 0x14) {
                if (g_playthrough_state.checkpoint == 0) {
                    background_objects[0].unk26 =
                        background_objects[0].x_pos.i.hi;
                    background_objects[0].unk1E =
                        background_objects[0].x_pos.i.hi;
                }
                if (g_Player.terrain_box != 0) {
                    if (g_playthrough_state.checkpoint >= 2) {
                        play_sound(5, 3, 0);
                        ZeroObjectState(arg0);
                        return;
                    }
                    if (arg0[0x14] == 0 || PL_14C != 0) {
                        play_sound(5, 6, 0);
                        arg0[0x14] = temp_s1;
                    }
                    func_800ED764();
                    if ((u32)D_80097420.frame_counter % 5 == 0) {
                        D_800F985C++;
                        func_800ED8AC();
                    }
                    if (func_80030234(&g_Player, g_Player.x_pos.i.hi,
                                      g_Player.terrain_box->unk1 +
                                          (g_Player.y_pos.i.hi +
                                           g_Player.terrain_box->unk3)) ==
                        0x3A) {
                        g_Player.x_pos.i.hi--;
                    }
                }
            }
        }
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

void func_80029F38();
s32 ZeroObjectState();
extern s8 D_8008EAB0;
extern struct X4_PlayerObj g_Player;
extern struct X4_BackgroundObj background_objects[3];

void func_800EDBB8(s32 arg0) {
    u16 oy;
    u16 ox;

    if (g_Player.action == 0x14) {
        D_8008EAB0 = 1;
        oy = background_objects[0].y_pos.i.hi;
        ox = background_objects[0].x_pos.i.hi;
        background_objects[1].unk4 = 5;
        background_objects[0].y_pos.i.hi = 0x3B0;
        background_objects[1].y_pos.i.hi = 0x3C0;
        background_objects[2].y_pos.i.hi = 0x3B0;
        background_objects[0].unk24 = 0x17C0;
        background_objects[0].unk1C = 0x17C0;
        background_objects[1].x_pos.i.hi = 0;
        background_objects[0].unk4C = 1;
        background_objects[1].unk4C = 1;
        background_objects[2].unk4C = 1;
        background_objects[0].unk26 = 0;
        background_objects[0].unk1E = 0;
        background_objects[0].unk2A = 0x3B0;
        background_objects[0].unk22 = 0x3B0;
        background_objects[0].unk28 = 0x3B0;
        background_objects[0].unk20 = 0x3B0;
        D_800CCEED = 1;
        background_objects[0].x_pos.i.hi = ox - 0x1240;
        background_objects[2].x_pos.i.hi = background_objects[0].x_pos.i.hi / 2;
        {
            s16 d = g_Player.x_pos.i.hi - ox;
            g_Player.x_pos.i.hi = d + background_objects[0].x_pos.i.hi;
        }
        {
            s16 d = g_Player.y_pos.i.hi - oy;
            g_Player.y_pos.i.hi = d + background_objects[0].y_pos.i.hi;
        }
        {
            s16 d = g_Player.unk18.i.hi - ox;
            g_Player.unk18.i.hi = d + background_objects[0].x_pos.i.hi;
        }
        {
            s16 d = g_Player.unk1C.i.hi - oy;
            g_Player.unk1C.i.hi = d + background_objects[0].y_pos.i.hi;
        }
        func_80029F38(background_objects[0].x_pos.i.hi - 0x30,
                      background_objects[0].x_pos.i.hi + 0x170, 0x380, 0x4D0,
                      0);
        ZeroObjectState(arg0);
    }
}

#define func_80041AB8 func_800EDD00
#define D_80075FD8 D_800F8C28
#include "../shared/save_file/func_80041AB8.c"
#undef func_80041AB8
#undef D_80075FD8

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 ZeroObjectState(); /* extern */

void func_800EDD3C(void* arg0) {
    if (D_800CCEED == 0) {
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
        return;
    }
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"

M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);
extern struct X4_PlayerObj g_Player;
extern s16 D_80097202;

void func_800EDD7C(struct X4_MainObj* arg0) {
    if (D_80097202 >= 0x1240) {
        g_Player.x_pos.i.hi = 0x12E0;
        func_8003D308(0x14, g_Player.facing);
        arg0->state++;
    }
}

// clang-format off
#define func_800E9878 func_800EDDD8
#define D_800F35A0 D_800F8C7C
#define D_800F35A8 D_800F8C84
#define D_800F35D0 D_800F8CAC
#define D_800F35D4 D_800F8CB0
#define D_800F4018 D_800F9860
#define D_800F401C D_800F9864
#include "../shared/rock_06/func_800E9878.c"
#undef func_800E9878
#undef D_800F35A0
#undef D_800F35A8
#undef D_800F35D0
#undef D_800F35D4
#undef D_800F4018
#undef D_800F401C

#define func_800E9A30 func_800EDF90
#define D_800F3608 D_800F8CE4
#include "../shared/rock_06/func_800E9A30.c"
#undef func_800E9A30
#undef D_800F3608
// clang-format on

#define func_800E9D5C func_800EE2BC
#define background_objects background_objects
#include "../shared/rock_06/func_800E9D5C.c"
#undef func_800E9D5C
#undef background_objects

#define func_80048DC8 func_800EE3F8
#define D_80077BC0 D_800F8CD8
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800EE444(void) {
    despawn_object();
}

// clang-format off
#define func_800E9F04 func_800EE464
#define D_800F362C D_800F8D08
#define D_800F3654 D_800F8D30
#define D_800F365C D_800F8D38
#define D_800F3660 D_800F8D3C
#include "../shared/rock_06/func_800E9F04.c"
#undef func_800E9F04
#undef D_800F362C
#undef D_800F3654
#undef D_800F365C
#undef D_800F3660
// clang-format on

#define func_800EA0EC func_800EE64C
#define g_class4_slots g_class4_slots
#include "../shared/rock_06/func_800EA0EC.c"
#undef func_800EA0EC
#undef g_class4_slots

// clang-format off
INCLUDE_ASM("rock_07/nonmatchings/E9860", func_800EE790);
// clang-format on

#define func_80048DC8 func_800EEA90
#define D_80077BC0 D_800F8D40
#include "../shared/d1000/func_80048DC8.c"
#undef func_80048DC8
#undef D_80077BC0

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800EEADC(void) {
    func_8002CA54();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002C9D4(); /* extern */

void func_800EEAFC(void) {
    func_8002C9D4();
}

#define func_800ECAB8 func_800EEB1C
#define g_class4_slots g_class4_slots
#include "../shared/rock_06/func_800ECAB8.c"
#undef func_800ECAB8
#undef g_class4_slots

// clang-format off
#define func_800ECBEC func_800EEC50
#define D_800F39F4 D_800F8D68
#define D_800F3A14 D_800F8D88
#define D_800F3A18 D_800F8D8C
#define func_800ECAB8 func_800EEB1C
#include "../shared/rock_06/func_800ECBEC.c"
#undef func_800ECBEC
#undef D_800F39F4
#undef D_800F3A14
#undef D_800F3A18
#undef func_800ECAB8

#define func_800ECE74 func_800EEED8
#define D_800F3A0C D_800F8D80
#define D_800F3A10 D_800F8D84
#define D_800F3A1C D_800F8D90
#define D_800F3A2C D_800F8DA0
#define func_800ECAB8 func_800EEB1C
#include "../shared/rock_06/func_800ECE74.c"
#undef func_800ECE74
#undef D_800F3A0C
#undef D_800F3A10
#undef D_800F3A1C
#undef D_800F3A2C
#undef func_800ECAB8

#define func_800ED09C func_800EF100
#define func_800ECAB8 func_800EEB1C
#include "../shared/rock_06/func_800ED09C.c"
#undef func_800ED09C
#undef func_800ECAB8

#include "../shared/rock_07/func_800EFB14.c"

#define func_800EDC9C func_800EFD00
#define D_800F3A0C D_800F8D80
#define D_800F3A10 D_800F8D84
#define D_800F3A1C D_800F8D90
#define func_800ECAB8 func_800EEB1C
#include "../shared/rock_06/func_800EDC9C.c"
#undef func_800EDC9C
#undef D_800F3A0C
#undef D_800F3A10
#undef D_800F3A1C
#undef func_800ECAB8

#define func_800ECDE8 func_800F00B4
#define D_800F6B9C D_800F8D94
#include "../shared/rock_04/func_800ECDE8.c"
#undef func_800ECDE8
#undef D_800F6B9C
// clang-format on

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object();                                    /* extern */
s32 func_80030ECC();                                     /* extern */
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);         /* extern */
M2C_UNK func_80049EBC(void*, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_800F8D84;

void func_800F0114(void* arg0) {
    u8 temp_v0;

    M2C_FIELD(arg0, s8*, 3) = 0;
    if (M2C_FIELD(arg0, s8*, 2) == 3) {
        func_80030ECC();
        if (!(M2C_FIELD(arg0, u8*, 0x85) & 3)) {
            func_80049EBC(arg0, 1, 0x20, 0x20);
        }
        if (!(M2C_FIELD(arg0, u8*, 0x85) & 7)) {
            func_800477E4(3, &D_800F8D84, arg0);
        }
        temp_v0 = M2C_FIELD(arg0, u8*, 0x85);
        if (temp_v0 != 0) {
            M2C_FIELD(arg0, u8*, 0x85) = (u8)(temp_v0 - 1);
            return;
        }
    }
    despawn_object(arg0);
}

#include "common.h"

void func_800F01B4(void) {
}

// clang-format off
INCLUDE_ASM("rock_07/nonmatchings/E9860", func_800F01BC);
// clang-format on

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
s32 func_80027BA0();
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 check_enemy_hits(void*);
M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
extern s8 D_80097244;
extern s32 D_800F8DD8;

void func_800F036C(void* arg0) {
    s16 rect[4];
    s8 state;

    M2C_FIELD(arg0, s32*, 0x18) = M2C_FIELD(arg0, s32*, 8);
    M2C_FIELD(arg0, s32*, 0x1C) = M2C_FIELD(arg0, s32*, 0xC);
    M2C_FIELD(arg0, u8*, 0) |= 0x10;
    animate_object(arg0);
    if (check_enemy_hits(arg0) < 0) {
        M2C_FIELD(arg0, u8*, 3) = 0;
        rect[0] = M2C_FIELD(arg0, u16*, 0xA) - 0x10;
        rect[1] = M2C_FIELD(arg0, u16*, 0xE) + 0x1F0;
        if (M2C_FIELD(arg0, s8*, 2) == 0) {
            rect[2] = 2;
        } else {
            rect[2] = 1;
        }
        rect[3] = 1;
        func_80027BA0(0, M2C_FIELD(arg0, s16*, 0xA) - 0x10,
                      M2C_FIELD(arg0, s16*, 0xE) - 0x10, (u8*)rect);
        D_80097244 = 1;
        if (M2C_FIELD(arg0, s8*, 2) == 0) {
            func_800477E4(5, &D_800F8DD8, arg0);
        } else {
            M2C_FIELD(arg0, u16*, 0xA) -= 8;
            func_800477E4(3, &D_800F8DD8, arg0);
        }
        state = 2;
    } else {
        if (is_off_screen(arg0, 0x30, 0x30) == 0) {
            func_8002CCB0(arg0, 0x20, 0x20);
            return;
        }
        state = 3;
    }
    M2C_FIELD(arg0, u8*, 4) = state;
}

#define func_800EA1D8 func_800F04A4
#define D_800FAA64 D_800F8DE0
#include "../shared/d1000/func_800EA1D8.c"
#undef func_800EA1D8
#undef D_800FAA64

#include "common.h"

#define M2C_UNK s32

s32 despawn_object(); /* extern */

void func_800F04F0(void) {
    ((M2C_UNK(*)())despawn_object)();
}

#include "common.h"

#define M2C_UNK s32

s32 func_8002CA54(); /* extern */

void func_800F0510(void) {
    func_8002CA54();
}
