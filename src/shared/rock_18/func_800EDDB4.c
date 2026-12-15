// rolefeed (3.1 T4): func_800EDDB4 of src/rock_18/E9860.c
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
#define M2C_UNK s32
#include "mmx6/x4.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EFBFC(void*, u8, s16, s16);
extern struct X4_EngineObj g_playthrough_state;
extern s16 D_800F0E98[];

#define DIGIT(c, n)                                                            \
    func_800EFBFC(self, (c), self->x_pos.i.hi + D_800F0E98[(n)],               \
                  self->y_pos.i.hi + D_800F0E98[(n) + 1])

#define PAIR(v, n)                                                             \
    {                                                                          \
        hi_ = (v) / 10;                                                        \
        lo_ = (v) % 10;                                                        \
        DIGIT(hi_ + 0x3F, (n));                                                \
        DIGIT(lo_ + 0x3F, (n) + 2);                                            \
    }

void func_800EDDB4(struct X4_BaseObj* self) {
    s32 time;
    s32 lo_;
    s32 hi_;
    s32 hours;
    s32 minutes;
    s32 seconds;

    if ((u32)((u8)g_playthrough_state.character_state.bytes[0] - 1) < 8U) {
        time = ((s32*)&g_playthrough_state)[0x43C / 4];
    } else {
        time = ((s32*)&g_playthrough_state)[0x90 / 4];
    }
    DIGIT(0x49, 4);
    DIGIT(0x4A, 10);
    if (time > 100 * 60 * FRAMES_PER_SECOND - 1) {
        DIGIT(0x48, 0);
        DIGIT(0x48, 2);
        DIGIT(0x44, 6);
        DIGIT(0x48, 8);
        DIGIT(0x48, 12);
        DIGIT(0x48, 14);
    } else if (time <= 0) {
        DIGIT(0x3F, 0);
        DIGIT(0x3F, 2);
        DIGIT(0x3F, 6);
        DIGIT(0x3F, 8);
        DIGIT(0x3F, 12);
        DIGIT(0x3F, 14);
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
