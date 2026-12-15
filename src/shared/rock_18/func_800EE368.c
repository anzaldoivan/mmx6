// rolefeed (3.1 T4): func_800EE368 of src/rock_18/E9860.c
#include "common.h"
#include "mmx6/version_values.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

M2C_UNK func_800139A0(M2C_UNK);
M2C_UNK reset_level();
void func_800EA3F0(s32, s32, s32, s32);
void func_800EA470(s32, s32, s32, s32, s32);
extern struct X4_BackgroundObj background_objects[3];
#include "mmx6/state.h"

#include "common.h"
#include "mmx6/x4.h"

void func_800EFBFC(void*, u8, s16, s16);
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800F0EB8[];

#define TIME(e, i) (((s32*)(e))[0x43C / 4 + (i)])
#define TIMEP(e, i) (*(s32*)((u8*)(e) + (i) * 4 + 0x43C))
#define TIMES(e) ((s32*)((u8*)(e) + 0x43C))

#define DIGIT(c, n)                                                            \
    func_800EFBFC(self, (c), self->x_pos.i.hi + D_800F0EB8[(n)],               \
                  self->y_pos.i.hi + D_800F0EB8[(n) + 1])

#define PAIR(v, n)                                                             \
    {                                                                          \
        hi_ = (v) / 10;                                                        \
        lo_ = (v) % 10;                                                        \
        DIGIT(hi_ + base, (n));                                                \
        DIGIT(lo_ + base, (n) + 2);                                            \
    }

void func_800EE368(struct X4_BaseObj* self) {
    struct X4_EngineObj* e = &g_playthrough_state;
    s32* best;
    s32* times;
    s32 time;
    s32 base;
    s32 lo_;
    s32 hi_;
    s32 hours;
    s32 minutes;
    s32 seconds;

    if (TIME(e, 0) == 0 || e->character_state.bytes[1] != 0) {
        time = TIME(&g_playthrough_state,
                    g_playthrough_state.character_state.bytes[0]);
        base = 0xCE;
    } else {
        times = TIMES(e);
        best = &times[e->character_state.bytes[0]];
        if (TIME(e, 0) < *best) {
            *best = TIME(e, 0);
            base = 0xC2;
        } else {
            base = 0xCE;
        }
        time = TIME(&g_playthrough_state,
                    g_playthrough_state.character_state.bytes[0]);
    }
    DIGIT(base + 0xA, 4);
    DIGIT(base + 0xB, 10);
    if (time > 100 * 60 * FRAMES_PER_SECOND - 1) {
        DIGIT(base + 9, 0);
        DIGIT(base + 9, 2);
        DIGIT(base + 5, 6);
        DIGIT(base + 9, 8);
        DIGIT(base + 9, 12);
        DIGIT(base + 9, 14);
    } else if (time <= 0) {
        DIGIT(base, 0);
        DIGIT(base, 2);
        DIGIT(base, 6);
        DIGIT(base, 8);
        DIGIT(base, 12);
        DIGIT(base, 14);
    } else {
        hours = time / (60 * FRAMES_PER_SECOND);
        minutes = time / FRAMES_PER_SECOND;
#if VERSION > VER_US
        minutes %=
            FRAMES_PER_SECOND; /* EU: minutes mod 50, not minus hours * 60 */
#else
        minutes -= hours * 60;
#endif
        seconds = time % FRAMES_PER_SECOND;
        if (hours >= 100) {
            hours = 99;
        }
        PAIR(hours, 0);
        PAIR(minutes, 6);
        seconds = seconds * 100 / FRAMES_PER_SECOND;
        PAIR(seconds, 12);
    }
    self->state = 2;
}
