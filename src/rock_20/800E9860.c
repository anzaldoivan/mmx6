// clang-format off
// clang-format on

#include "common.h"
#include "mmx6/version_values.h"
#include "mmx6/x4.h"
#include "mmx6/rock_20.h"

/* JP cuts unit E9860 in four (config/jp/rock_20.manual.txt): E9860_jp_a (part 1, up to func_800E9B58, then JP's
 * func_800EEDAC), E9860_jp_b (part 2, func_800E9C4C, then JP's func_800EEF84), E9860_jp_c (part 3, func_800E9D40 to
 * func_800EAA80, then JP's func_800EF3D8), E9860 (part 4, the rest). The three are functions JP moved from 800EE878.c
 * (src/shared/rock_20/, T7.c2; asm between the parts until then). Each JP-only unit defines its UNIT_ marker and
 * includes this file; US and EU compile every part in E9860. */
#if VERSION < VER_US
#if defined(UNIT_E9860_JP_A)
#define E9860_PART 1
#elif defined(UNIT_E9860_JP_B)
#define E9860_PART 2
#elif defined(UNIT_E9860_JP_C)
#define E9860_PART 3
#else
#define E9860_PART 4
#endif
#else
#define E9860_PART 0
#endif
#define E9860_IN(n) (E9860_PART == 0 || E9860_PART == (n))

void func_800F02A0(s32, s32, s32, s32);
void func_800F0784(s32);

#define ENG ((u8*)g_playthrough_state)
#define S_2 (((u8*)arg0)[0x2])
#define S_3 (((u8*)arg0)[0x3])
#define S_60 (((u8*)arg0)[0x60])
#if E9860_IN(1)

void func_800E98E0(void* arg0) {
    extern u8 g_playthrough_state[];
    u8* e = ENG;

    switch ((s8)e[0x27]) {
    case 0:
        if ((u32)(e[0x26] - 1) < 8U) {
            S_60 |= 1 << ((s8)e[0x26] - 1);
            func_800F02A0((u8)(0xF8), (s8)(2), (s32)(0x140), (s16)(0x3C));
        } else {
            func_800F02A0((u8)(0xF9), (s8)(2), (s32)(0x140), (s16)(0x3C));
        }
        func_800F02A0((u8)(0xF0), (s8)(2), (s32)(0x140), (s16)(0x9A));
        break;
    case 1:
        func_800F02A0((u8)(0xF7), (s8)(2), (s32)(0x140), (s16)(0x9A));
        if ((u32)(e[0x26] - 1) < 8U) {
            func_800F02A0((u8)(0xF8), (s8)(2), (s32)(0x140), (s16)(0x3C));
        } else {
            func_800F02A0((u8)(0xF9), (s8)(2), (s32)(0x140), (s16)(0x3C));
        }
        break;
    case 2:
        func_800F02A0((u8)(0xF7), (s8)(2), (s32)(0x140), (s16)(0x9A));
        if ((u32)(e[0x26] - 1) < 8U) {
            func_800F02A0((u8)(0xF8), (s8)(2), (s32)(0x140), (s16)(0x3C));
        } else {
            func_800F02A0((u8)(0xF9), (s8)(2), (s32)(0x140), (s16)(0x3C));
        }
        break;
    }
    func_800F02A0((u8)(0x91), (s8)(1), (s32)(0x1F), (s16)(0x18));
    S_3 = 0;
    func_800F0784(0);
    func_800F02A0((u8)(6), (s8)(2), (s32)(0xD2), (s16)(0x9A));
    func_800F02A0((u8)(7), (s8)(3), (s32)(0xD2), (s16)(0xA8));
    func_800F02A0((u8)(8), (s8)(4), (s32)(0xD2), (s16)(0xB6));
    func_800F02A0((u8)(9), (s8)(5), (s32)(0xD2), (s16)(0xC4));
    func_800F02A0((u8)(4), (s8)(6), (s32)(0xD2), (s16)(0xD2));
    func_800F02A0((u8)(0xF1), (s8)(3), (s32)(0x190), (s16)(0xA8));
    func_800F02A0((u8)(0xF2), (s8)(4), (s32)(0x190), (s16)(0xB6));
    func_800F02A0((u8)(0xF3), (s8)(5), (s32)(0x180), (s16)(0xC4));
    func_800F02A0((u8)(0xF4), (s8)(6), (s32)(ROCK_20_800E98E0_TEXT_F4_X),
                  (s16)(0xD2));
    D_800F48F0 = 6;
    {
        u8* f = ENG;
        f[0x28] = 1;
    }
    S_2++;
}
#endif

#undef ENG
#undef S_2
#undef S_3
#undef S_60

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/globals.h"
#include "mmx6/rock_20.h"
#define M2C_UNK s32

s32 play_sound(); /* extern */
extern u16 D_800C4570;
extern u8 D_800CCEF8;
extern u16 D_800F36B0[];
extern u16 D_800F48EC;

#if E9860_IN(1)
#include "../shared/rock_20/func_800E9B58.c"
#endif

/* JP's func_800EEDAC (0x800EB2DC); US/EU compile it in 800EE878.c */
#if E9860_PART == 1
#include "../shared/rock_20/func_800EEDAC.c"
#endif

// clang-format off
#if E9860_IN(2)
#define func_800E9B58 func_800E9C4C
#define D_800F36B0 D_800F36C0
#include "../shared/rock_20/func_800E9B58.c"
#undef func_800E9B58
#undef D_800F36B0
#endif

/* JP's func_800EEF84 (0x800EB4CC); US/EU compile it in 800EE878.c */
#if E9860_PART == 2
#include "../shared/rock_20/func_800EEF84.c"
#endif

#if E9860_IN(3)
#define func_800E9B58 func_800E9D40
#define D_800F36B0 D_800F36C0
#include "../shared/rock_20/func_800E9B58.c"
#undef func_800E9B58
#undef D_800F36B0
#endif
// clang-format on

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_20.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F02A0(s32, s32, s32, s32);
void func_800F04C8(void*, u8, s8, s32, s32);
s32 func_800F05AC(s32);
s32 func_800F05E8(u8);
s32 func_800F0724(u8, s32);
void func_800F0784(s32);
extern u8 D_800CCEF8;
extern s32 D_800F370C[];
extern s16 D_800F3920[];
extern u16 D_800F48EC;
extern u8 D_800F48F2;
extern u8 D_800F48F5;

#define S_2 M2C_FIELD(self, u8*, 0x2)
#define S_3 M2C_FIELD(self, s8*, 0x3)
#define S_6C M2C_FIELD(self, s32*, 0x6C)
#define S_70 M2C_FIELD(self, s32*, 0x70)

#if E9860_IN(3)
void func_800E9E34(void* self) {
    s32* e;
    s32* f;
    s32 mask;
    s32 mask2;
    s32 i;
    s8 n;

    for (; (s8)D_800F48F2 >= 0; D_800F48F2++) {
        if (func_800F05E8(D_800F48F2) != 0) {
            if (D_800F48F7 == 0) {
                S_3 = 2;
                func_800F0784(2);
                func_800F02A0((u8)(0xBA), (s8)(2), (s32)(0xD2), (s16)(0x9A));
                D_800F48F7 = 1;
            }
            func_800F04C8(self, D_800F48F2, (s8)(D_800F48F5 + 2), 0xDC,
                          D_800F3920[(s8)D_800F48F5 + 1]);
            if (part_by_reploid[D_800F48F2] != 0) {
                i = func_800F05AC(part_by_reploid[D_800F48F2]);
                {
                    s32* t = D_800F370C;
                    e = &t[i * 3];
                }
                switch (e[0]) {
                case 1:
                    mask = 0x100 << ((u8)func_800F0724(D_800F48F2, 1) - 1);
                    if (!(S_6C & mask)) {
                        func_800F02A0((u8)(((u8*)e)[4]),
                                      (s8)((s8)(D_800F48F5 + 2)), (s32)(0x48),
                                      (s16)(D_800F3920[(s8)D_800F48F5 + 1] -
                                            ROCK_20_800E9E34_TEXT_Y_SHIFT));
                    }
                    break;
                case 2:
                    mask2 = 0x01000000
                            << ((u8)func_800F0724(D_800F48F2, 2) - 1);
                    if (!(S_6C & mask2)) {
                        func_800F02A0((u8)(((u8*)e)[4]),
                                      (s8)((s8)(D_800F48F5 + 2)), (s32)(0x48),
                                      (s16)(D_800F3920[(s8)D_800F48F5 + 1] -
                                            ROCK_20_800E9E34_TEXT_Y_SHIFT));
                    }
                    break;
                default:
                    f = &D_800F370C[i * 3];
                    if (!(S_70 & f[0])) {
                        func_800F02A0((u8)(((u8*)f)[4]),
                                      (s8)((s8)(D_800F48F5 + 2)), (s32)(0x48),
                                      (s16)(D_800F3920[(s8)D_800F48F5 + 1] -
                                            ROCK_20_800E9E34_TEXT_Y_SHIFT));
                    }
                    break;
                }
            }
            if ((s8)++D_800F48F5 == 4) {
                D_800F48F2++;
                break;
            }
        }
    }
    n = D_800F48F5;
    if (n != 0) {
        D_800F48EE = 0;
        D_800CCEF8 = 1;
        D_800F48F0 = n + 1;
        D_800F48EC = D_800F36CC;
        S_2 = S_2 + 1;
    } else {
        S_2 = 4;
    }
}
#endif

#if E9860_IN(3)
#include "../shared/rock_20/func_800EA11C.c"
#endif

#include "common.h"
#include "mmx6/globals.h"
#include "mmx6/rock_20.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800F02A0(s32, s32, s32, s32);
s32 func_800F05AC(s32);
s32 func_800F05E8(u8);
s32 func_800F0724(u8, s32);
void func_800F0784(s32);
extern u8 D_800CCEF8;
extern u8 D_800CCF2B[];
extern u8 D_800CCF31[];
extern s32 D_800F370C[];
extern s16 D_800F3920[];
extern u16 D_800F48EC;
extern u8 D_800F48F2;
extern u8 D_800F48F4;
extern u8 D_800F48F5;

#define S_2 M2C_FIELD(self, u8*, 0x2)
#define S_3 M2C_FIELD(self, s8*, 0x3)
#define S_38 M2C_FIELD(self, s8*, 0x38)
#define S_6C M2C_FIELD(self, s32*, 0x6C)
#define S_70 M2C_FIELD(self, s32*, 0x70)

#define LINE(a, b, pos)                                                        \
    {                                                                          \
        func_800F02A0(                                                         \
            (u8)((a)), (s8)((s8)(D_800F48F5 + 2)), (s32)(0x48),                \
            (s16)((pos)[(s8)D_800F48F5 + 1] - ROCK_20_800E9E34_TEXT_Y_SHIFT)); \
        func_800F02A0((u8)((b)), (s8)((s8)(D_800F48F5 + 2)), (s32)(0xDC),      \
                      (s16)((pos)[(s8)D_800F48F5 + 1]));                       \
    }

#define HEADER()                                                               \
    if (D_800F48F8 == 0) {                                                     \
        func_800F02A0((u8)(0x24), (s8)(1), (s32)(0xC8), (s16)(0x9A));          \
        D_800F48F8 = 1;                                                        \
    }

#if E9860_IN(3)
void func_800EA1F0(void* self) {
    extern u8 g_playthrough_state[];
    s16* pos;
    s32* e;
    s32* f;
    s32 mask;
    s32 mask2;
    s32 i;
    u8* m;
    s8 n;

    {
        while ((s8)D_800F48F2 >= 0) {
            if (func_800F05E8(D_800F48F2) != 0) {
                if (part_by_reploid[D_800F48F2] != 0) {
                    if (D_800F48F7 == 0) {
                        S_3 = 2;
                        func_800F0784(2);
                        D_800F48F7 = 1;
                    }
                    i = func_800F05AC(part_by_reploid[D_800F48F2]);
                    {
                        s32* t = D_800F370C;
                        e = &t[i * 3];
                    }
                    switch (e[0]) {
                    case 1:
                        mask = 0x100 << ((u8)func_800F0724(D_800F48F2, 1) - 1);
                        if (!(S_6C & mask)) {
                            HEADER();
                            LINE(((u8*)e)[4], ((u8*)e)[5], D_800F3920);
                            D_800CCF2B[S_38] += 2;
                            S_6C |= mask;
                            D_800F48F5++;
                        }
                        break;
                    case 2:
                        mask2 = 0x01000000
                                << ((u8)func_800F0724(D_800F48F2, 2) - 1);
                        if (!(S_6C & mask2)) {
                            HEADER();
                            LINE(((u8*)e)[4], ((u8*)e)[5], D_800F3920);
                            D_800CCF31[S_38] += 2;
                            S_6C |= mask2;
                            D_800F48F5++;
                        }
                        break;
                    default: {
                        s32* t = D_800F370C;
                        f = &t[i * 3];
                    }
                        if (!(S_70 & f[0])) {
                            HEADER();
                            LINE(((u8*)f)[4], ((u8*)f)[5], D_800F3920);
                            S_70 |= f[0];
                            D_800F48F5++;
                        }
                        break;
                    }
                }
                if ((s8)D_800F48F5 == 4) {
                    D_800F48F2++;
                    break;
                }
            }
            D_800F48F2++;
        }
    }
    if ((s8)D_800F48F2 < 0 && (s8)D_800F48F5 < 4) {
        s8 req = D_800F48F4;
        if (req == 1) {
            D_800F48F4 = 0;
            if (D_800F48F7 == 0) {
                S_3 = 2;
                func_800F0784(2);
                D_800F48F7 = req;
            }
            if (D_800F48F8 == 0) {
                func_800F02A0((u8)(0x24), (s8)(1), (s32)(0xC8), (s16)(0x9A));
                D_800F48F8 = req;
            }
            switch (g_playthrough_state[0x69] ^ g_playthrough_state[0xC8]) {
            case 0x1:
                LINE(D_800F3844[1], D_800F3844[2], D_800F3920);
                break;
            case 0x2:
                LINE(D_800F3844[4], D_800F3844[5], D_800F3920);
                break;
            case 0x4:
                LINE(D_800F3844[7], D_800F3844[8], D_800F3920);
                break;
            case 0x8:
                LINE(D_800F3844[10], D_800F3844[11], D_800F3920);
                break;
            case 0x10:
                LINE(D_800F3844[13], D_800F3844[14], D_800F3920);
                break;
            case 0x20:
                LINE(D_800F3844[16], D_800F3844[17], D_800F3920);
                break;
            case 0x40:
                LINE(D_800F3844[19], D_800F3844[20], D_800F3920);
                break;
            case 0x80:
                LINE(D_800F3844[22], D_800F3844[23], D_800F3920);
                break;
            }
            D_800F48F5++;
        }
    }
    n = D_800F48F5;
    if (n != 0) {
        D_800F48EE = 0;
        D_800CCEF8 = 1;
        D_800F48F0 = n + 1;
        D_800F48EC = D_800F36CC;
        S_2 = S_2 + 1;
    } else {
        S_2 = 3;
    }
}
#endif

#if E9860_IN(3)
#define func_800EA11C func_800EAA80
#include "../shared/rock_20/func_800EA11C.c"
#undef func_800EA11C
#endif

/* JP's func_800EF3D8 (0x800EC32C); US/EU compile it in 800EE878.c */
#if E9860_PART == 3
#include "../shared/rock_20/func_800EF3D8.c"
#endif

#if E9860_IN(4)
#define func_800EA11C func_800EAB54
#include "../shared/rock_20/func_800EA11C.c"
#undef func_800EA11C
#endif
