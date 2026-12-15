#include "common.h"
#include "mmx6/x4.h"

#define F16(p, o) (*(s16*)((u8*)(p) + (o)))
#define SPAD (*(u8**)0x1F80004C)
#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 func_8002D380(void*, void*);
extern struct X4_PlayerObj g_Player;

s32 func_800F3158(void* arg0) {
    s16 dx;
    s16 dy;
    s32 dir;
    u8 mode;
    s32 ret = 0;

    // Separate block pointers keep the player base reloaded per distance, as the retail code does.
    {
        void* a = &g_Player;
        void* b = arg0;

        dx = (F16(a, 0xA) - F16(b, 0xA)) >= 0 ? F16(a, 0xA) - F16(b, 0xA)
                                              : F16(b, 0xA) - F16(a, 0xA);
    }
    {
        void* a = &g_Player;
        void* b = arg0;

        dy = (F16(a, 0xE) - F16(b, 0xE)) >= 0 ? F16(a, 0xE) - F16(b, 0xE)
                                              : F16(b, 0xE) - F16(a, 0xE);
    }
    dir = func_8002D380(arg0, &g_Player);
    mode = SPAD[0x81];
    if (mode < 2) {
        if (ABS(dx) >= 0x40 || ABS(dy) < 0x60) {
            if (mode == 0) {
                if ((u8)(dir - 8) < 0x11) {
                    ret = 1;
                    SPAD[0x83] = dir & 0x1E;
                }
            } else if ((u8)(dir - 9) >= 0xF) {
                ret = 1;
                SPAD[0x83] = dir & 0x1E;
            }
        }
    } else if (ABS(dx) < 0x80 && (u8)(dir - 0x10) < 0x11) {
        ret = 1;
        SPAD[0x83] = dir & 0x1E;
    }
    return ret;
}
