#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK open_text_box(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
s32 is_text_box_seen(M2C_UNK);
M2C_UNK set_text_box_seen(M2C_UNK);

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F23D8(void* self) {
    D_800FDA70++;
    func_8002B410(&D_800FD9D0, &D_800FD930, 0x50, D_800FDA70, 0x60);
    load_palette(0x60, &D_800FD9D0, 5);
    if (D_800FDA70 >= 0x60) {
        if (is_text_box_seen(1) == 0) {
            open_text_box(1, 0xFF, 0);
            set_text_box_seen(1);
        }
        F(u8, 6)++;
    }
}

#undef F

#include "common.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F249C(void* arg0) {
    if (D_8008EAFC == 0) {
        func_800F3E10(arg0, 1);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x32;
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define B(p, o) M2C_FIELD(p, u8*, o)
#define SB(p, o) M2C_FIELD(p, s8*, o)
#define H(p, o) M2C_FIELD(p, s16*, o)

void func_800F24E4(void* arg0) {
    if (--H(arg0, 0x7C) == 0) {
        SB(arg0, 0x7) = -1;
        B(arg0, 0x6)++;
    }
}

#include "../shared/rock_11/func_800F2518.c"

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK load_palette(M2C_UNK, M2C_UNK*, M2C_UNK);
M2C_UNK func_8002B410(M2C_UNK*, M2C_UNK*, M2C_UNK, s32, s32);
void func_800F3E10(void* arg0, s32 arg1);

#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F252C(void* self) {
    F(u8, 7) = 0;
    func_800F3E10(self, 2);
    func_800F3E10(self, 0x10);
    func_800F3E10(self, 0x11);
    func_800F3E10(self, 0x12);
    func_800F3E10(self, 0x13);
    func_8002B410(&D_800FD730, &D_800FD530, 0x100, D_800FDA70, 0x60);
    load_palette(0x3C, &D_800FD730, 0x10);
    func_8002B410(&D_800FD9D0, &D_800FD930, 0x50, D_800FDA70, 0x60);
    load_palette(0x60, &D_800FD9D0, 5);
    F(s16, 0x7C) = 3;
    F(u8, 6)++;
}

#undef F

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F2624(void* arg0) {
    M2C_FIELD(arg0, s8*, 7) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F2638(void* arg0) {
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#include "mmx6/globals.h"

#define M2C_UNK s32

M2C_UNK func_8003D330();       /* extern */
s32 func_800F0050(void* self); /* extern */

void func_800F264C(s32 arg0) {
    D_800E4480 = 0;
    func_8003D330();
    func_800F0050(arg0);
}

#define func_8003744C func_800F2680
#define D_80073C1C D_800FCA70
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F26BC(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 6;
    func_800F3E10(arg0, 0x10);
    func_800F3E10(arg0, 0x11);
    func_800F3E10(arg0, 0x12);
    func_800F3E10(arg0, 0x13);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x3C;
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "../shared/rock_11/func_800F2724.c"

#define func_8003744C func_800F2760
#define D_80073C1C D_800FCA78
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 random_byte();
void func_800F3E10(void* arg0, s32 arg1);

void func_800F279C(void* arg0) {
    M2C_FIELD(arg0, s8*, 7) = 6;
    func_800F3E10(arg0, 0x20);
    func_800F3E10(arg0, 0x21);
    func_800F3E10(arg0, 0x22);
    func_800F3E10(arg0, 0x23);
    func_800F3E10(arg0, 0x24);
    M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
    M2C_FIELD(arg0, s16*, 0x7E) = random_byte() % 3 + 3;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#define func_800F2724 func_800F2840
#include "../shared/rock_11/func_800F2724.c"
#undef func_800F2724

#include "common.h"

void func_800F287C(void) {
}

#define func_8003744C func_800F2884
#define D_80073C1C D_800FCA84
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F28C0(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 6;
    func_800F3E10(arg0, 2);
    func_800F3E10(arg0, 0x10);
    func_800F3E10(arg0, 0x11);
    func_800F3E10(arg0, 0x12);
    func_800F3E10(arg0, 0x13);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2934(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 7) = 6;
        func_800F3E10(arg0, 0x30);
        func_800F3E10(arg0, 0x31);
        func_800F3E10(arg0, 0x32);
        func_800F3E10(arg0, 0x33);
        func_800F3E10(arg0, 0x34);
        func_800F3E10(arg0, 0x35);
        M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#include "common.h"
#include "mmx6/rock_11.h"

void func_800F4254(void* arg0, u8 arg1);
extern u8 D_800FD522;

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define SH(p, o) (*(s16*)((u8*)(p) + (o)))

void func_800F29CC(void* arg0) {
    UB(arg0, 0x7) = 0;
    if (SH(arg0, 0x7C) != 0) {
        if (--SH(arg0, 0x7C) == 0x12) {
            D_800FD51B = 0;
            D_800FD51E = 0;
            D_800FD51A = 0;
            D_800FD522 = 0;
            func_800F4254(arg0, 0x10);
            func_800F4254(arg0, 0x11);
            func_800F4254(arg0, 0x12);
            func_800F4254(arg0, 0x13);
            UB(arg0, 0x6) = UB(arg0, 0x6) + 1;
        }
    }
}

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2A70(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (D_800FD51B == -3) {
        M2C_FIELD(arg0, u8*, 7) = 6;
        func_800F3E10(arg0, 0x36);
        func_800F3E10(arg0, 0x37);
        func_800F3E10(arg0, 0x38);
        func_800F3E10(arg0, 0x39);
        func_800F3E10(arg0, 0x3A);
        func_800F3E10(arg0, 0x3B);
        M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#define func_800F2724 func_800F2B08
#include "../shared/rock_11/func_800F2724.c"
#undef func_800F2724

#define func_8003744C func_800F2B44
#define D_80073C1C D_800FCA98
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 func_800F0050(void* self);            /* extern */
void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2B80(void* arg0) {
    if (D_800FD520 == 1) {
        func_800F0050((s32)arg0);
        return;
    }
    D_800FD51C = 0;
    M2C_FIELD(arg0, u8*, 7) = 6;
    func_800F3E10(arg0, 2);
    func_800F3E10(arg0, 0x10);
    func_800F3E10(arg0, 0x11);
    func_800F3E10(arg0, 0x12);
    func_800F3E10(arg0, 0x13);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2C20(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 7) = 6;
        func_800F3E10(arg0, 0x40);
        func_800F3E10(arg0, 0x41);
        func_800F3E10(arg0, 0x42);
        func_800F3E10(arg0, 0x43);
        func_800F3E10(arg0, 0x44);
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F4254(void* arg0, u8 arg1);

void func_800F2CA8(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    func_800F4254(arg0, 0x40);
    M2C_FIELD(arg0, s16*, 0x7C) = 0xB4;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2CE8(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 7) = 6;
        func_800F3E10(arg0, 0x45);
        func_800F3E10(arg0, 0x46);
        func_800F3E10(arg0, 0x47);
        func_800F3E10(arg0, 0x48);
        func_800F3E10(arg0, 0x49);
        {
            // !FAKE: depin: dropping it breaks the match (30/35)
            register s32 t asm("$2") = M2C_FIELD(arg0, u8*, 6);
            M2C_FIELD(arg0, s16*, 0x7C) = 0x4B;
            M2C_FIELD(arg0, u8*, 6) = t + 1;
        }
    }
}

#define func_800F2724 func_800F2D74
#include "../shared/rock_11/func_800F2724.c"
#undef func_800F2724

#define func_8003744C func_800F2DB0
#define D_80073C1C D_800FCAAC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

s32 func_800F0050(void* self);            /* extern */
void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2DEC(struct X4_MainObj* self) {
    if (D_800CCF38 < 2) {
        func_800F0050((s32)self);
        return;
    }
    self->unk7 = 6;
    func_800F3E10(self, 2);
    func_800F3E10(self, 0x10);
    func_800F3E10(self, 0x11);
    func_800F3E10(self, 0x12);
    func_800F3E10(self, 0x13);
    self->unk7C = 0x28;
    self->action_phase++;
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F2E84(void* arg0) {
    M2C_FIELD(arg0, u8*, 7) = 0;
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        M2C_FIELD(arg0, u8*, 7) = 6;
        func_800F3E10(arg0, 0x50);
        func_800F3E10(arg0, 0x51);
        func_800F3E10(arg0, 0x52);
        func_800F3E10(arg0, 0x53);
        func_800F3E10(arg0, 0x54);
        M2C_FIELD(arg0, s16*, 0x7C) = 0x6C;
        M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
    }
}

#include "common.h"
#include "mmx6/x4.h"

void func_800F440C(s8 arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];
extern u8 D_800E987C[];

void func_800F2F10(u8* self) {
    u16 pos[4];

    __builtin_memcpy(pos, D_800E987C, 8);
    self[7] = 0;
    switch (--*(s16*)(self + 0x7C)) {
    case 1:
        func_800F440C(0xB, 0x10, background_objects[0].x_pos.u.hi + pos[0],
                      background_objects[0].y_pos.u.hi + pos[1]);
        break;
    case 0:
        func_800F440C(0xB, 0x10, background_objects[0].x_pos.u.hi + pos[2],
                      background_objects[0].y_pos.u.hi + pos[3]);
        *(s16*)(self + 0x7C) = 0x28;
        self[6]++;
        break;
    }
}

// clang-format off
#define func_80042214 func_800F3010
#define func_800429D4 func_800F0050
#include "../shared/main/func_80042214.c"
#undef func_80042214
#undef func_800429D4
// clang-format on

#define func_8003744C func_800F304C
#define D_80073C1C D_800FCABC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);     /* extern */
void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F3088(void* arg0) {
    start_pad_vibration(7);
    D_800FD51D = 0;
    M2C_FIELD(arg0, u8*, 7) = 6;
    func_800F3E10(arg0, 0x70);
    func_800F3E10(arg0, 0x71);
    func_800F3E10(arg0, 0x72);
    func_800F3E10(arg0, 0x73);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "common.h"
#include "mmx6/globals.h"

s32 func_8002B2F8(s32);
extern s32 D_80090C9C;
extern s8 D_80090D56;
extern s8 D_8009742C;
extern s8 D_800CF850;

#define F3104(type, off) (*(type*)((u8*)self + (off)))

void func_800F3104(void* self) {
    F3104(u8, 0x7) = 0;
    if (--F3104(s16, 0x7C) == 0) {
        func_8002B2F8(0);
        D_80090D56 = 0;
        D_8009742C = 0;
        D_800CF850 = 0;
        D_80090C9C = 0x10000;
        D_800C4560 |= 1;
        F3104(s16, 0x7C) = 3;
        F3104(u8, 0x6)++;
    }
}

#undef F3104

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s16 D_80090D5C;
#include "mmx6/state.h"
#include "mmx6/globals.h"
extern s16 D_80097430;
extern s16 D_800CF854;

void func_800F3190(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == -1) {
        M2C_FIELD(arg0, s16*, 0x7C) = 3;
        D_800CF854 += 1;
        D_80097430 += 0x20;
        D_80090D5C += 0x400;
        D_800C4560 |= 1;
        if ((u16)D_800CF854 >= 0x1F) {
            M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
        }
    }
    if (D_80097420.frame_counter & 3) {
        func_8002943C(2, 5, 2);
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 random_byte();
extern struct X4_BackgroundObj background_objects[3];

#define TB (D_800FB26C + 0xE44)
#define F(type, off) M2C_FIELD(self, type*, off)

void func_800F3254(void* self) {
    s32 r;

    background_objects[0].unk24 = 0x1080;
    background_objects[0].unk28 = D_800FD52A;
    F(s8, 0x6) = 0;
    F(s8, 0x87) = D_800FD514;
    r = random_byte() & 0xF;
    F(s8, 0x85) = r;
    F(s8, 0x86) = 0;
    F(u8, 0x5) = TB[F(s8, 0x87) * 128 + r * 8];
}

#undef F
#undef TB

#define func_8003744C func_800F32D8
#define D_80073C1C D_800FCAD0
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);     /* extern */
M2C_UNK func_8003D308(M2C_UNK, M2C_UNK);  /* extern */
void func_800F3E10(void* arg0, s32 arg1); /* extern */

void func_800F3314(void* arg0) {
    start_pad_vibration(7);
    func_8003D308(0x14, 0x40);
    D_800FD51D = 0;
    M2C_FIELD(arg0, u8*, 7) = 6;
    func_800F3E10(arg0, 0x70);
    func_800F3E10(arg0, 0x71);
    func_800F3E10(arg0, 0x72);
    func_800F3E10(arg0, 0x73);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x28;
    M2C_FIELD(arg0, s16*, 0x7E) = 0x3C;
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "common.h"
#include "mmx6/globals.h"

s32 func_8002B2F8(s32);
extern s32 D_80090C9C;
extern s8 D_80090D56;
extern s8 D_8009742C;
extern s8 D_800CF850;

#define F33A4(type, off) (*(type*)((u8*)self + (off)))

void func_800F33A4(void* self) {
    F33A4(u8, 0x7) = 0;
    if (--F33A4(s16, 0x7C) == 0) {
        func_8002B2F8(0);
        D_80090D56 = 0;
        D_8009742C = 0;
        D_800CF850 = 0;
        D_80090C9C = 0x10000;
        D_800C4560 |= 1;
        F33A4(s16, 0x7C) = 3;
        F33A4(u8, 0x6)++;
    }
    if (--F33A4(s16, 0x7E) == 0) {
        F33A4(s16, 0x7E) = 0x3C;
    }
}

#undef F33A4

#include "common.h"

void func_80013A48(s8 arg0);

void func_800F3450(u8* arg0) {
    if (--*(s16*)(arg0 + 0x7C) == 0) {
        func_80013A48(0x19);
        {
            // !FAKE: increment temp lands in the second return register as in retail
            register s32 t asm("$3") = arg0[6] + 1;
            arg0[6] = t;
        }
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8003D330();
extern struct X4_BackgroundObj background_objects[3];

void func_800F34A4(void* arg0) {
    if (D_80097420.transition.fade_amount == 0) {
        func_8003D330();
        background_objects[0].unk24 = 0x1430;
        background_objects[0].unk28 = D_800FD52A;
        M2C_FIELD(arg0, s8*, 0x4) = 3;
        M2C_FIELD(arg0, s8*, 0x5) = 0;
        M2C_FIELD(arg0, s8*, 0x6) = 0;
        M2C_FIELD(arg0, s8*, 0x7) = 0;
    }
}

#define func_8003744C func_800F3508
#define D_80073C1C D_800FCAEC
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK start_pad_vibration(M2C_UNK);             /* extern */
M2C_UNK func_8002943C(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void func_800F3E10(void* arg0, s32 arg1);         /* extern */

void func_800F3544(void* arg0) {
    start_pad_vibration(7);
    D_800FD51D = 0;
    func_8002943C(8, 3, 2);
    M2C_FIELD(arg0, s8*, 7) = 6;
    func_800F3E10(arg0, 0x70);
    func_800F3E10(arg0, 0x71);
    func_800F3E10(arg0, 0x72);
    func_800F3E10(arg0, 0x73);
    M2C_FIELD(arg0, s16*, 0x7C) = 0x50;
    M2C_FIELD(arg0, s16*, 0x7E) = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#define func_8003744C func_800F35D4
#define D_80073C1C D_800FCB14
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F4254(void* arg0, u8 arg1);
M2C_UNK func_800F4534(void*, M2C_UNK);

void func_800F3610(void* arg0) {
    if (--M2C_FIELD(arg0, s16*, 0x7C) == 0) {
        D_800FD51E = 0;
        D_800FD51B = 0;
        func_800F4254(arg0, 0x20);
        ((void (*)(void*, M2C_UNK))func_800F4534)(arg0, 0);
        M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) - 1);
    }
}

#define func_8003744C func_800F367C
#define D_80073C1C D_800FCB24
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

void func_800F36B8(struct X4_MainObj* self) {
    if (--self->unk7C == 0) {
        D_800FD51B = -1;
        self->action_phase--;
    }
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK set_animation_frame(void*, M2C_UNK, s8);
s32 is_off_screen(void*, M2C_UNK, M2C_UNK);

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800F36F8(void* arg0) {
    switch (F(u8, 0x2) & 0xF) {
    case 1:
        ((void (*)(void*, s32, s32))set_animation_frame)(
            arg0, 0x25, D_80097420.frame_counter & 1);
        F(s16, 0xA) += 6;
        break;
    case 2:
        ((void (*)(void*, s32, s32))set_animation_frame)(
            arg0, 0x21, D_80097420.frame_counter & 1);
        F(s16, 0xE) -= 6;
        break;
    case 3:
        ((void (*)(void*, s32, s32))set_animation_frame)(
            arg0, 0x22, D_80097420.frame_counter & 1);
        F(s16, 0xA) -= 6;
        F(s16, 0xE) += 6;
        break;
    }
    if (is_off_screen(arg0, 0x20, 0x20) == 1) {
        F(u8, 0x4) = 3;
    }
}

#define func_8003744C func_800F37F8
#define D_80073C1C D_800FCB34
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

void func_800F3834(void) {
}

#include "common.h"

void func_800F383C(void) {
}

#include "common.h"

void func_800F3844(void) {
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

s32 func_8002D654(s8*, u8*);
extern struct X4_PlayerObj g_Player;
extern void (*D_800FCB78[])(struct X4_MainObj*);

void func_800F384C(struct X4_MainObj* self) {
    s32 r;

    D_800FCB78[self->action_phase](self);
    r = func_8002D654((s8*)self, (u8*)&g_Player);
    if (r == 1 && D_800FD51B == 0) {
        D_800FD51B = r;
    }
}

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F38C4(s8* self) {
    s32 y;

    M2C_FIELD(self, u8**, 0x50) = D_800FB26C + 0x104C;
    M2C_FIELD(self, s16*, 0x7C) = 0xA00;
    M2C_FIELD(self, u8*, 0x3) = 0;
    M2C_FIELD(self, s16*, 0x7E) = 0;
    y = M2C_FIELD(self, u16*, 0xE) - 0xE;
    M2C_FIELD(self, u16*, 0xE) = y;
    M2C_FIELD(self, u16*, 0x84) = M2C_FIELD(self, u16*, 0xA);
    M2C_FIELD(self, u16*, 0x86) = y;
    M2C_FIELD(self, u8*, 0x6) = M2C_FIELD(self, u8*, 0x6) + 1;
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

void func_800F402C(void* arg0, s32 arg1); /* extern */

void func_800F3908(struct X4_MainObj* self) {
    s8 v;

    if (--self->unk7C == 0) {
        self->on_screen = 0;
        D_800FD51A = 0;
        D_800FD51B = 2;
        self->state = 3;
        return;
    }
    v = D_800FD51B;
    if (v == 1) {
        D_800FD516 = self->x_pos.u.hi;
        D_800FD518 = self->y_pos.u.hi;
        self->on_screen = v;
        D_800FD51A = v;
        func_800F402C(self, 4);
    }
}

#include "common.h"

void func_800F39A0(void) {
}

#include "common.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800477E4(M2C_UNK, M2C_UNK*, void*);
extern void (*D_800FCB88[])(void*);

// str 0x800FC9A0 sha1=44c6d6c2ecd801e25abad8013bf897c534962379 = "printable byte run: a table, not text"
void func_800F39A8(void* arg0) {
    if (D_800FD51C == 0) {
        if (M2C_FIELD(arg0, s8*, 6) != 3) {
            ((void (*)(s32, void*, void*))func_800477E4)(4, &D_800FC9A0, arg0);
        }
        M2C_FIELD(arg0, s32*, 0x54) = 0;
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, s8*, 4) = 3;
        M2C_FIELD(arg0, s8*, 6) = 0;
        return;
    }
    D_800FCB88[M2C_FIELD(arg0, s8*, 6)](arg0);
}

#include "common.h"
#include "mmx6/rock_11.h"

void func_800F3A34(u8* arg0) {
    if (((s8*)arg0)[0x45] == 1) {
        *(u8**)(arg0 + 0x54) = D_800FB26C + 0x1060;
        arg0[6] = arg0[6] + 1;
    }
}

#include "common.h"
#define M2C_UNK s32

s32 set_animation();
M2C_UNK func_800F1A90(void* self, u8 arg1);

void func_800F3A60(u8* arg0) {
    if (--*(s16*)(arg0 + 0x7C) == 0) {
        ((void (*)(void*, u8))func_800F1A90)(arg0, 0x30);
        ((void (*)(void*, s32))set_animation)(arg0, 0x3B);
        *(u16*)(arg0 + 0x7C) = 0x28;
        arg0[6] = arg0[6] + 1;
    }
}

#include "common.h"
#define M2C_UNK s32

s32 set_animation();

void func_800F3AC4(u8* arg0) {
    s32 t;

    t = *(u16*)(arg0 + 0x7C) - 1;
    *(u16*)(arg0 + 0x7C) = t;
    if ((t << 0x10) == 0) {
        ((void (*)(void*, s32))set_animation)(arg0, 0x53);
        arg0[6] = 1;
    }
}

#include "common.h"

void func_800F3B10(void) {
}

#define func_8003744C func_800F3B18
#define D_80073C1C D_800FCB58
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F3B54(void* arg0) {
    D_800FD51C = 0;
    M2C_FIELD(arg0, u8*, 6) = (u8)(M2C_FIELD(arg0, u8*, 6) + 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F41D0(void* arg0, u8 arg1, s16 arg2, s16 arg3);
extern struct X4_BackgroundObj background_objects[3];

void func_800F3B70(void* arg0) {
    M2C_FIELD(arg0, s16*, 0x7C) = 3;
    D_800FD51F = 0;
    func_800F41D0(arg0, 0x20, background_objects[0].x_pos.u.hi + 0x10,
                  background_objects[0].y_pos.u.hi + 8);
    func_800F41D0(arg0, 0x20, background_objects[0].x_pos.u.hi + 0x130,
                  background_objects[0].y_pos.u.hi + 8);
    M2C_FIELD(arg0, u8*, 6) = M2C_FIELD(arg0, u8*, 6) + 1;
}

#include "common.h"
#include "mmx6/rock_11.h"

s32 random_byte();
extern u8 D_800FCB40[];
extern s16 D_800FD524;

#define F_06(p) (*(u8*)((u8*)(p) + 0x6))
#define F_7C(p) (*(s16*)((u8*)(p) + 0x7C))
#define F_8C(p) (*(s8*)((u8*)(p) + 0x8C))
#define F_8D(p) (*(s8*)((u8*)(p) + 0x8D))

void func_800F3C10(void* arg0) {
    s32 t;

    t = (u16)F_7C(arg0) - 1;
    D_800FD524 = 0;
    F_7C(arg0) = t;
    if ((s16)t == 0) {
        if (D_800FCB40[F_8D(arg0) + F_8C(arg0) * 6] == 0xFF) {
            F_8C(arg0) = random_byte() & 3;
            F_8D(arg0) = 0;
            F_7C(arg0) = 0x78;
        }
        D_800FD524 = D_800FCB40[F_8D(arg0) + F_8C(arg0) * 6];
        F_7C(arg0) = 0x5A;
        F_8D(arg0)++;
    }
    if (D_800FD521 < 5) {
        F_06(arg0)++;
    }
}

#include "common.h"

void func_800F3D14(void) {
}

#include "common.h"

void func_800F3D1C(void) {
}

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_11.h"
#define M2C_UNK s32

s32 play_sound();
extern s8 D_800CCF5C;
extern s16 D_800FDA72;

void func_800F3D24(u8* self) {
    s8 state = *(s8*)(self + 0x89);

    if (state == 0) {
        return;
    }
    switch (state) {
    case 1:
        D_800CCEF4 = state;
        *(s8*)(self + 0x5C) = state;
        D_800FDA72 = 3;
        *(void**)(self + 0x50) = 0;
        *(void**)(self + 0x54) = 0;
        self[0x89]++;
        break;
    case 2:
        if (--D_800FDA72 == 0) {
            play_sound(0, 0xE, 0);
            D_800FDA72 = 3;
        }
        if (++*(s8*)(self + 0x5C) == D_800CCF5C) {
            void* a;
            void* b;
            self[0x89] = 0;
            a = D_800FB26C + 0x1044;
            *(void**)(self + 0x50) = a;
            a = 0;
            b = D_800FB26C + 0x1048;
            *(void**)(self + 0x54) = b;
        }
        break;
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

struct X4_VisualObj* find_free_visual_obj(void);

void func_800F3E10(void* arg0, s32 arg1) {
    void* obj;
    u8 b = arg1;

    obj = find_free_visual_obj();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = 0x41;
        M2C_FIELD(obj, u8*, 1) = 0xB;
        M2C_FIELD(obj, u8*, 2) = b;
        M2C_FIELD(obj, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(obj, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(obj, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        {
            s32 a = M2C_FIELD(arg0, u16*, 0xA);
            M2C_FIELD(obj, s16*, 8) = 0;
            M2C_FIELD(obj, s16*, 0xA) = a;
        }
        {
            s32 e = M2C_FIELD(arg0, u16*, 0xE);
            M2C_FIELD(obj, s16*, 0xC) = 0;
            M2C_FIELD(obj, void**, 0x50) = arg0;
            M2C_FIELD(obj, s16*, 0xE) = e;
        }
        M2C_FIELD(obj, s16*, 0x40) = M2C_FIELD(arg0, s16*, 0x40);
        M2C_FIELD(obj, s16*, 0x42) = M2C_FIELD(arg0, s16*, 0x42) & 0x7FFF;
        M2C_FIELD(obj, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F3EC4 (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
struct X4_VisualObj* find_free_visual_obj(void);
extern u32* D_80095098;

void func_800F3EC4(void* arg0, u8 arg1, s16 arg2, s16 arg3) {
    void* obj;
    s32 t;

    obj = find_free_visual_obj();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = 0x41;
        M2C_FIELD(obj, u8*, 1) = 0xB;
        M2C_FIELD(obj, u8*, 2) = arg1;
        M2C_FIELD(obj, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        t = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(obj, u8*, 0x14) = 0;
        M2C_FIELD(obj, s16*, 0xA) = arg2;
        M2C_FIELD(obj, s16*, 8) = 0;
        M2C_FIELD(obj, s16*, 0xE) = arg3;
        M2C_FIELD(obj, s16*, 0xC) = 0;
        M2C_FIELD(obj, void**, 0x50) = arg0;
        M2C_FIELD(obj, s32*, 0x30) = t;
        M2C_FIELD(obj, s16*, 0x40) = M2C_FIELD(arg0, s16*, 0x40) + 0x400;
        M2C_FIELD(obj, u16*, 0x40) =
            D_80095098[func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 1] >> 7;
        M2C_FIELD(obj, s16*, 0x42) =
            (((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 1) * 4 + 0x20) % 16) |
            (((func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 1 + 8) / 4 + 0x1E0)
             << 6);
        M2C_FIELD(obj, u8**, 0x3C) =
            (u8*)SPAD20_800F3EC4 +
            SPAD20_800F3EC4[func_8002A47C(M2C_FIELD(arg0, s8*, 1)) + 1];
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

struct X4_VisualObj* find_free_visual_obj(void);

void func_800F402C(void* arg0, s32 arg1) {
    void* obj;
    u8 b = arg1;

    obj = find_free_visual_obj();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = 0x41;
        M2C_FIELD(obj, u8*, 1) = 0xB;
        M2C_FIELD(obj, u8*, 2) = b;
        M2C_FIELD(obj, u8*, 0x15) = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(obj, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(obj, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        {
            s32 a = M2C_FIELD(arg0, u16*, 0xA);
            M2C_FIELD(obj, s16*, 8) = 0;
            M2C_FIELD(obj, s16*, 0xA) = a;
        }
        {
            s32 e = M2C_FIELD(arg0, u16*, 0xE);
            void* d = D_800FD510;
            M2C_FIELD(obj, s16*, 0xC) = 0;
            M2C_FIELD(obj, void**, 0x50) = d;
            M2C_FIELD(obj, s16*, 0xE) = e;
        }
        M2C_FIELD(obj, s16*, 0x40) = M2C_FIELD(arg0, s16*, 0x40);
        M2C_FIELD(obj, s16*, 0x42) = M2C_FIELD(arg0, s16*, 0x42) & 0x7FFF;
        M2C_FIELD(obj, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(obj, u8*, 0x47) = M2C_FIELD(arg0, u8*, 0x47);
    }
}

#include "../shared/rock_11/func_800F40F4.c"

#include "common.h"

void* func_8002C458();

void func_800F41D0(void* arg0, u8 arg1, s16 arg2, s16 arg3) {
    u8* p;

    p = func_8002C458();
    if (p != 0) {
        p[0] = 0x41;
        p[1] = 0x1C;
        *(void**)(p + 0x7C) = arg0;
        p[2] = arg1;
        *(s16*)(p + 0xA) = arg2;
        *(s16*)(p + 0x8) = 0;
        *(s16*)(p + 0xE) = arg3;
        *(s16*)(p + 0xC) = 0;
        p[0x14] = 0;
    }
}

#include "common.h"

void* enemy_slot_alloc();
extern u8 D_800FD522;

#define UB(p, o) (*(u8*)((u8*)(p) + (o)))
#define UH(p, o) (*(u16*)((u8*)(p) + (o)))
#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

void func_800F4254(void* arg0, u8 arg1) {
    void* obj;
    u8 b;
    u16 h;

    obj = enemy_slot_alloc();
    if (obj != 0) {
        UB(obj, 0) = 0x41;
        UB(obj, 1) = 0x18;
        b = UB(arg0, 0x15);
        P(obj, 0x80) = arg0;
        UB(obj, 2) = arg1;
        UB(obj, 0x15) = b;
        h = UH(arg0, 0xA);
        UH(obj, 8) = 0;
        UH(obj, 0xA) = h;
        h = UH(arg0, 0xE);
        UH(obj, 0xC) = 0;
        UH(obj, 0xE) = h;
        UH(obj, 0x42) = UH(arg0, 0x42) & 0x7FFF;
        W(obj, 0x30) = W(arg0, 0x30);
        W(obj, 0x3C) = W(arg0, 0x3C);
        UH(obj, 0x40) = UH(arg0, 0x40);
        UB(obj, 0x14) = UB(arg0, 0x14);
        if ((arg1 & 0xF0) == 0x10 && (arg1 & 0xF)) {
            D_800FD522 += 1;
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void* enemy_slot_alloc();

void func_800F4328(void* arg0, u8 arg1, s16 arg2, s16 arg3) {
    void* obj;
    u8 b15;

    obj = enemy_slot_alloc();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = 0x41;
        M2C_FIELD(obj, u8*, 1) = 0x18;
        b15 = M2C_FIELD(arg0, u8*, 0x15);
        M2C_FIELD(obj, void**, 0x80) = arg0;
        M2C_FIELD(obj, u8*, 2) = arg1;
        M2C_FIELD(obj, s16*, 0xA) = arg2;
        M2C_FIELD(obj, s16*, 8) = 0;
        M2C_FIELD(obj, s16*, 0xE) = arg3;
        M2C_FIELD(obj, s16*, 0xC) = 0;
        M2C_FIELD(obj, u8*, 0x15) = b15;
        M2C_FIELD(obj, s16*, 0x42) = M2C_FIELD(arg0, u16*, 0x42) & 0x7FFF;
        M2C_FIELD(obj, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
        M2C_FIELD(obj, s32*, 0x3C) = M2C_FIELD(arg0, s32*, 0x3C);
        M2C_FIELD(obj, u16*, 0x40) = M2C_FIELD(arg0, u16*, 0x40);
        M2C_FIELD(obj, u8*, 0x14) = M2C_FIELD(arg0, u8*, 0x14);
        if ((arg1 & 0xF0) == 0x30) {
            D_800FD521++;
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define SPAD20_800F440C (*(s32**)0x1F800020)

s32 func_8002A47C(s32);
void* enemy_slot_alloc();
extern u32* D_80095098;

void func_800F440C(s8 arg0, u8 arg1, s16 arg2, s16 arg3) {
    void* obj;

    obj = enemy_slot_alloc();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = 0x41;
        M2C_FIELD(obj, u8*, 1) = arg0;
        M2C_FIELD(obj, u8*, 2) = arg1;
        M2C_FIELD(obj, s16*, 0xA) = arg2;
        M2C_FIELD(obj, s16*, 8) = 0;
        M2C_FIELD(obj, s16*, 0xE) = arg3;
        M2C_FIELD(obj, s16*, 0xC) = 0;
        M2C_FIELD(obj, u16*, 0x40) = D_80095098[func_8002A47C(arg0)] >> 7;
        M2C_FIELD(obj, s16*, 0x42) =
            ((func_8002A47C(M2C_FIELD(obj, s8*, 1)) * 4 + 0x20) % 16) |
            (((func_8002A47C(M2C_FIELD(obj, s8*, 1)) + 8) / 4 + 0x1E0) << 6);
        M2C_FIELD(obj, u8**, 0x3C) =
            (u8*)SPAD20_800F440C +
            SPAD20_800F440C[func_8002A47C(M2C_FIELD(obj, s8*, 1))];
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

struct X4_QuadObj* alloc_class6_slot(void);

M2C_UNK func_800F4534(void* arg0, M2C_UNK arg1) {
    void* obj;
    u8 b = arg1;

    obj = alloc_class6_slot();
    {
        // !FAKE: pin the active-flag constant to the return register before the null test
        register s32 one asm("$2") = 1;
        if (obj != 0) {
            M2C_FIELD(obj, u8*, 0) = one;
            M2C_FIELD(obj, u8*, 1) = 0;
            M2C_FIELD(obj, u8*, 2) = b;
            M2C_FIELD(obj, u16*, 0xA) = 0;
            M2C_FIELD(obj, u16*, 0xE) = 0;
            M2C_FIELD(obj, void**, 0x5C) = arg0;
        }
    }
}

#include "common.h"
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

struct X4_QuadObj* alloc_class6_slot(void);

void func_800F4588(void* arg0, s32 arg1) {
    void* obj;
    u8 b = arg1;

    obj = alloc_class6_slot();
    if (obj != 0) {
        M2C_FIELD(obj, u8*, 0) = M2C_FIELD(arg0, u8*, 0);
        M2C_FIELD(obj, u8*, 1) = M2C_FIELD(arg0, u8*, 1);
        M2C_FIELD(obj, u8*, 2) = b;
        M2C_FIELD(obj, s32*, 0x5C) = M2C_FIELD(arg0, s32*, 0x5C);
        M2C_FIELD(obj, u16*, 0xA) = 0;
        M2C_FIELD(obj, u16*, 0xE) = 0;
        M2C_FIELD(obj, u16*, 0x34) = M2C_FIELD(arg0, u16*, 0x34);
        M2C_FIELD(obj, u8*, 0x37) = M2C_FIELD(arg0, u8*, 0x37);
        M2C_FIELD(obj, s32*, 0x14) = M2C_FIELD(arg0, s32*, 0x14);
        M2C_FIELD(obj, s32*, 0x18) = M2C_FIELD(arg0, s32*, 0x18);
        M2C_FIELD(obj, s32*, 0x1C) = M2C_FIELD(arg0, s32*, 0x1C);
        M2C_FIELD(obj, s32*, 0x20) = M2C_FIELD(arg0, s32*, 0x20);
        M2C_FIELD(obj, s32*, 0x24) = M2C_FIELD(arg0, s32*, 0x24);
        M2C_FIELD(obj, s32*, 0x28) = M2C_FIELD(arg0, s32*, 0x28);
        M2C_FIELD(obj, s32*, 0x2C) = M2C_FIELD(arg0, s32*, 0x2C);
        M2C_FIELD(obj, s32*, 0x30) = M2C_FIELD(arg0, s32*, 0x30);
    }
}

#include "common.h"

#define M2C_UNK s32

s32 random_byte();                             /* extern */
M2C_UNK func_8004A0C0(M2C_UNK, s16, s16, s32); /* extern */

void func_800F4664(s16 arg0, s16 arg1) {
    func_8004A0C0(0, arg0, arg1, (random_byte() & 1) ^ 1);
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
extern void (*D_800FCBB8[])(void*);

void func_800F46B4(void* arg0) {
    if (D_800FD51D != 0) {
        M2C_FIELD(arg0, u8*, 0x3) = 0;
        M2C_FIELD(arg0, u8*, 0x4)++;
        return;
    }
    ((void (*)(void*))animate_object)(arg0);
    if ((M2C_FIELD(arg0, u8*, 0x2) & 0xF) != 0x30) {
        func_8002CCB0(arg0, 0x30, 0x30);
    } else {
        func_8002CCB0(arg0, 0x30, 0xA0);
    }
    D_800FCBB8[M2C_FIELD(arg0, s8*, 0x5)](arg0);
    func_80030ECC(arg0);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F475C(void) {
    ZeroObjectState();
}

#define func_8003744C func_800F477C
#define D_80073C1C D_800FCBC8
#include "../shared/entity/state_dispatch.c"
#undef func_8003744C
#undef D_80073C1C

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F4E20(u8* arg0, u8 arg1, s16 arg2, s16 arg3);

#define F(type, off) M2C_FIELD(arg0, type*, off)

void func_800F47B8(void* arg0) {
    s16 i;
    s16 j;

    if (++F(s16, 0x88) == 0x10) {
        F(u8, 0x3) = 0;
        F(u8, 0x4)++;
        return;
    }
    j = 0x27;
    for (i = 0; i < (0xF - F(s16, 0x88)) / 4; i++) {
        j -= 2;
        if (j >= 0) {
            func_800F4E20(arg0, 3, j, 1);
        }
    }
}

#include "common.h"

void func_800F4894(void) {
}

#include "common.h"

void func_800F489C(void) {
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

s32 play_sound();
extern struct X4_BackgroundObj background_objects[3];
extern s32 D_800FCBA0;

void func_800F48A4(u8* arg0) {
    arg0[0x14] = 0;
    arg0[3] = 0;
    *(void**)(arg0 + 0x50) = &D_800FCBA0;
    *(s16*)(arg0 + 0xA) = background_objects[0].x_pos.u.hi + D_800FD516;
    *(s16*)(arg0 + 0xE) = background_objects[0].y_pos.u.hi + D_800FD518;
    if (--*(s16*)(arg0 + 0x88) == 0) {
        play_sound(2, 0x39, arg0);
        arg0[4]++;
    }
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#define B(p, o) M2C_FIELD(p, u8*, o)
#define H(p, o) M2C_FIELD(p, s16*, o)

void func_800F493C(void* arg0) {
    B(arg0, 0x3) = 0;
    if (--H(arg0, 0x88) == 0) {
        B(arg0, 0x4)++;
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
extern void (*D_800FCBF4[])(void*);

void func_800F4970(void* arg0) {
    s8 v;

    if ((D_800FD51D != 0 && (v = M2C_FIELD(arg0, s8*, 0x2), v < 5) && v >= 3) ||
        (D_800FD51E != 0 && M2C_FIELD(arg0, s8*, 0x2) == 4)) {
        M2C_FIELD(arg0, u8*, 0x3) = 0;
        M2C_FIELD(arg0, u8*, 0x4)++;
        return;
    }
    if (M2C_FIELD(arg0, s8*, 0x2) != 3 && M2C_FIELD(arg0, s8*, 0x5) != 4) {
        animate_object(arg0);
    }
    func_8002CCB0(arg0, 0x20, 0x20);
    (*(void (**)(void*))((M2C_FIELD(arg0, s8*, 0x5) << 2) + (s32)D_800FCBF4))(
        arg0);
}

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F4A4C(void) {
    ZeroObjectState();
}

#include "common.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();

void func_800F4A6C(void* arg0) {
    void* parent;
    s32 state;

    parent = M2C_FIELD(arg0, void**, 0x50);
    if (M2C_FIELD(parent, u8*, 0x7) & 4) {
        M2C_FIELD(arg0, u8*, 0x3) = 0;
        M2C_FIELD(arg0, u8*, 0x4) += 1;
        return;
    }
    state = M2C_FIELD(arg0, u8*, 0x2) & 0xF;
    if (state == 1) {
        if (M2C_FIELD(arg0, s8*, 0x45) == 2) {
            M2C_FIELD(arg0, u8*, 0x3) = 0;
            M2C_FIELD(arg0, u8*, 0x4) += 1;
            return;
        }
    } else if (state == 2 && M2C_FIELD(arg0, s8*, 0x45) == 1) {
        set_animation(arg0, 0);
    }
    M2C_FIELD(arg0, s16*, 0xA) =
        M2C_FIELD(parent, s16*, 0xA) + M2C_FIELD(arg0, s16*, 0x8);
    M2C_FIELD(arg0, s16*, 0xE) =
        M2C_FIELD(parent, s16*, 0xE) + M2C_FIELD(arg0, s16*, 0xC);
}

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F4B30(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 6) == 0) {
        M2C_FIELD(arg0, s8*, 3) = 1;
        M2C_FIELD(arg0, s8*, 6) = (s8)((u8)M2C_FIELD(arg0, s8*, 6) + 1);
        return;
    }
    M2C_FIELD(arg0, s8*, 0x16) = 7;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 is_off_screen(void*, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK apply_object_motion();              /* extern */

void func_800F4B68(void* arg0) {
    apply_object_motion();
    if (is_off_screen(arg0, 0x20, 0x40) == 1) {
        M2C_FIELD(arg0, s8*, 3) = 0;
        M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
    }
}

#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/rock_11.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 play_sound();

void func_800F4BB8(void* arg0) {
    s32 sub;

    M2C_FIELD(arg0, u8*, 0x3) = 0;
    M2C_FIELD(arg0, u8*, 0x6) = 0;
    M2C_FIELD(arg0, u8*, 0x4)++;
    switch (M2C_FIELD(arg0, s8*, 0x2) & 0xF0) {
    case 0:
        sub = M2C_FIELD(arg0, u8*, 0x2) & 0xF;
        switch (sub) {
        case 0:
            play_sound(2, 0x32, arg0);
            M2C_FIELD(arg0, u8*, 0x0) = 0x11;
            M2C_FIELD(arg0, s16*, 0x34) = 0x1F;
            M2C_FIELD(arg0, s8*, 0x37) = -1;
            M2C_FIELD(arg0, u8*, 0x5) = 0;
            break;
        case 1:
            M2C_FIELD(arg0, u8*, 0x5) = sub;
            break;
        }
        break;
    case 0x10: {
        s32 c7;
        s32 c13;

        sub = M2C_FIELD(arg0, u8*, 0x2) & 0xF;
        c7 = 7;
        c13 = 0x13;
        do {
        } while (0);
        sub += 0x14;
        M2C_FIELD(arg0, s16*, 0x34) = sub;
        M2C_FIELD(arg0, u8*, 0x36) = c7;
        M2C_FIELD(arg0, u8*, 0x0) = c13;
        M2C_FIELD(arg0, s16*, 0x48) = 0x1E;
        M2C_FIELD(arg0, s8*, 0x37) = -1;
        M2C_FIELD(arg0, u8*, 0x5) = 2;
        break;
    }
    }
    if (D_800FD51D != 0) {
        M2C_FIELD(arg0, u8*, 0x3) = 0;
        M2C_FIELD(arg0, u8*, 0x4)++;
    }
}

#include "common.h"
#include "mmx6/rock_11.h"

extern void (*D_800FCC18[])(void*);

void func_800F4CBC(u8* arg0) {
    if ((D_800FD51D != 0) || (D_800FD51E != 0)) {
        arg0[3] = 0;
        arg0[4] = arg0[4] + 1;
        return;
    }
    D_800FCC18[((s8*)arg0)[5]](arg0);
}

#include "common.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK stop_sound(M2C_UNK, M2C_UNK); /* extern */
s32 ZeroObjectState();                /* extern */

void func_800F4D28(void* arg0) {
    if (M2C_FIELD(arg0, s8*, 2) == 0) {
        stop_sound(2, 0x17);
    }
    ZeroObjectState(arg0);
}

#include "common.h"
#include "mmx6/rock_11.h"

void func_800F4D68(s8* arg0) {
    s8* p = arg0;
    s32 t = p[6];
    u8 u = ((u8*)p)[6];
    if (t == 0) {
        p[3] = D_800FD51A;
        ((u8*)p)[6] = u + 1;
        return;
    }
    p[3] = D_800FD51A;
    ((u8*)p)[4]++;
}

#include "common.h"

extern void (*D_800FCC28[])(s8*);

void func_800F4DA8(s8* arg0) {
    if ((*(s8**)(arg0 + 0x5C))[4] != 2) {
        arg0[3] = 0;
        ((u8*)arg0)[4]++;
        return;
    }
    D_800FCC28[arg0[6]](arg0);
}

#include "common.h"

void func_800F4E10(void) {
}

#include "common.h"

void func_800F4E18(void) {
}

#define func_800F40F4 func_800F4E20
#include "../shared/rock_11/func_800F40F4.c"
#undef func_800F40F4

// clang-format off
INCLUDE_RODATA("rock_11/nonmatchings/F0F30", D_800E99B4);
INCLUDE_RODATA("rock_11/nonmatchings/F0F30", D_800E99F4);
INCLUDE_RODATA("rock_11/nonmatchings/F0F30", D_800E9A1C);

// clang-format on
