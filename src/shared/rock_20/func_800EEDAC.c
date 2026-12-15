#include "common.h"
#include "mmx6/version_values.h"
#include "mmx6/x4.h"
#include "mmx6/engine_state.h"
#include "mmx6/rock_20.h"

void func_800F02A0(s32, s32, s32, s32);
void func_800F0784(s32);

/* A function JP moved inside unit E9860 (jp.pairs.manual.tsv, same table slot): US/EU compile it in 800EE878.c, JP
 * (0x800EB2DC) in 800E9860.c after func_800E9B58; JP adds a third digit draw (T7.c2). */
void func_800EEDAC(void* arg0) {
    u8* p;
    s8* e;
    s32 i;

    ((u8*)arg0)[3] = 1;
    func_800F0784(1);
    p = D_800F366C + 0x70;
    e = (s8*)&g_playthrough_state;
    i = e[0x26] - 1;
    func_800F02A0((u8)(p[i * 3]), (s8)(2), (s32)(0x48), (s16)(0x9A));
    func_800F02A0((u8)((p - -((e[0x26] - 1) * 3))[1]), (s8)(2), (s32)(0xDC),
                  (s16)(0x9A));
#if VERSION < VER_US /* JP: the third digit */
    func_800F02A0(0xB, (s8)(2), (p - -((e[0x26] - 1) * 3))[2] * 20 + 0xDC,
                  (s16)(0x9A));
#endif
    p = 0;
    *(s16*)(D_800F366C + ROCK_20_800F366C_VARS + 0x4) = 2;
    e[0x28] = 1;
    ((u8*)arg0)[2] = ((u8*)arg0)[2] + 1;
}
