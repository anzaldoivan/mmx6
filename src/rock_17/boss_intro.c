#include "common.h"
#include "mmx6/version.h"
#include "mmx6/globals.h"
#include "mmx6/sound.h"

extern u8 D_800E9860[];

// 0x800E9E2C tick_boss_intro: boss intro sound step.
// basis: community tweaks-index.tsv:329
// callers: none known
void tick_boss_intro(u8* arg0) {
    u8 buf[8];

    __builtin_memcpy(buf, D_800E9860 + 4, 8);
    if (--*(s16*)(arg0 + 4) == 0) {
#if VERSION < VER_US
        /* JP plays the intro sound buf picks by D_800CCEF6 (retail jal play_sound at 800EB4C0); US/EU keep the copy only. */
        play_sound(0, buf[D_800CCEF6 - 1], 0);
#endif
        *(s16*)(arg0 + 4) = 0xB4;
        arg0[1]++;
    }
}
