// prog rock_18 | system sprite | range -
/* mmx6/sprite_spawn.h -- the inline sprite spawn that rock_18's counter and menu draws expand (hand-edited).
 * A header, not a static function above its callers, so every body that includes it carries the helper. */
#ifndef MMX6_SPRITE_SPAWN_H
#define MMX6_SPRITE_SPAWN_H

#include "common.h"
#include "mmx6/x4.h"

void* alloc_sprite_slot();
extern struct X4_EngineObj g_playthrough_state;

static inline void spawn_sprite_2d(u8 spr, s16 x, s16 y) {
    u8* obj = alloc_sprite_slot();
    if (obj != 0) {
        obj[0] = 1;
        obj[1] = 0x2D;
        obj[2] = spr;
        *(s16*)(obj + 0xA) = x;
        *(s16*)(obj + 0xE) = y;
        obj[0x58] = 1;
        obj[0x59] = g_playthrough_state.unk1;
        obj[0x5A] = D_80097420.transition.selection;
    }
}

#endif
