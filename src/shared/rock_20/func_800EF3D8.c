#include "common.h"
#include "mmx6/version_values.h"
#include "mmx6/rock_20.h"

void func_800F02A0(s32, s32, s32, s32);
extern u8 D_800CCEF8;
extern u16 D_800F48EC;
extern u8 D_800F48F9;

/* A function JP moved inside unit E9860 (jp.pairs.manual.tsv, same table slot): US/EU compile it in 800EE878.c, JP
 * (0x800EC32C) in 800E9860.c after func_800EAA80; JP adds a third draw for D_800F48F9 1..3 (T7.c2). */
void func_800EF3D8(u8* arg0) {
    u8* p;

    p = D_800F3844;
    func_800F02A0((u8)((p - -((D_800F48F9 + 7) * 3))[1]), (s8)(2), (s32)(0x48),
                  (s16)(0xAF));
    func_800F02A0((u8)((p - -((D_800F48F9 + 7) * 3))[2]), (s8)(2), (s32)(0xDC),
                  (s16)(0xAF));
#if VERSION < VER_US
    switch (D_800F48F9) {
    case 1:
        func_800F02A0(0x93, (s8)(2), (s32)(0x190), (s16)(0xAF));
        break;
    case 2:
        func_800F02A0(0x93, (s8)(2), (s32)(0x190), (s16)(0xAF));
        break;
    case 3:
        func_800F02A0(0x93, (s8)(2), (s32)(0x1CC), (s16)(0xAF));
        break;
    }
#endif
    D_800F48F0 = 2;
    D_800F48EE = 0;
    D_800CCEF8 = 1;
    D_800F48EC = D_800F36CC;
    arg0[2]++;
}
