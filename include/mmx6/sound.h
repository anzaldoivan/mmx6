// prog main | system sound | range -
/* mmx6/sound.h -- the sound functions called outside sound/ (sound/sound.c) (hand-edited; Phase 2.5 T10.c2). Each prototype carries its definition's type
 * (an unprototyped `T f();` stays as its callers wrote it). Not included by x4.h: callers include it. */
#ifndef MMX6_SOUND_H
#define MMX6_SOUND_H

#include "common.h"
#include "mmx6/x4.h"

// defined s32 at src/main/sound/sound.c:12; the one spelling every src/ file uses: unprototyped, since shared
// bodies wrote the third argument as void* in some units and int in others
s32 play_sound();
// Phase 2.6 T10.c1: hoisted from the movement files' own declarations
void stop_sound(u8, u8);

#endif /* MMX6_SOUND_H */
