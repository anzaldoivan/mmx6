#include "common.h"

#define M2C_UNK s32

s32 func_8002D2D4(); /* extern */
extern s8 D_800CCF5C;
extern M2C_UNK D_800FF668;
#define D_800FF668_PTR ((u8*)&D_800FF668)

s32 func_800FB378(s32 arg0) {
    s8* p = (s8*)arg0;
    s32 tbl;
    u8 v;
    u8 w;
    s8 st;
    s32 i;
    u8 sw;

    p[6] = 0;
    if (p[2] == 0) {
        st = p[0x86];
        sw = p[0x86];
        if (st == 0) {
            if (D_800CCF5C / 2 >= p[0x5C]) {
                p[0x87] = func_8002D2D4() & 0xF;
                p[0x88] = 0;
                p[0x86] = 1;
                p[5] = D_800FF668_PTR[0x80 + p[0x87] * 8 + p[0x88]];
                p[0x88]++;
                return;
            }
        } else if (st == 1) {
            if (D_800CCF5C / 2 < p[0x5C]) {
                p[0x87] = func_8002D2D4() & 0xF;
                p[0x88] = 0;
                p[0x86] = 0;
                p[5] = D_800FF668_PTR[p[0x87] * 8 + p[0x88]];
                p[0x88]++;
                return;
            }
        }
        switch ((s8)sw) {
        case 0:
            tbl = (s32)D_800FF668_PTR;
            i = p[0x87];
            if (*(u8*)(p[0x88] + (i << 3) + tbl) == 0xFF) {
                p[0x87] = func_8002D2D4() & 0xF;
                p[0x88] = 0;
                p[5] = *(u8*)(p[0x87] * 8 + p[0x88] + tbl);
            } else {
                p[5] = *(u8*)(p[0x88] + (i << 3) + tbl);
            }
            p[0x88]++;
            break;
        case 1:
            tbl = (s32)(D_800FF668_PTR + 0x80);
            i = p[0x87];
            if (*(u8*)(p[0x88] + (i << 3) + tbl) == 0xFF) {
                p[0x87] = func_8002D2D4() & 0xF;
                p[0x88] = 0;
                p[5] = *(u8*)(p[0x87] * 8 + p[0x88] + tbl);
            } else {
                p[5] = *(u8*)(p[0x88] + (i << 3) + tbl);
            }
            p[0x88]++;
            break;
        case -1:
            p[0x87] = func_8002D2D4() & 0xF;
            p[0x88] = 0;
            v = D_800FF668_PTR[p[0x87] * 8 + p[0x88]];
            p[0x88]++;
            p[0x86] = 0;
            p[5] = v;
            return;
        }
    } else {
        if (p[0x86] == -1) {
            p[0x87] = func_8002D2D4() & 0xF;
            p[0x88] = 0;
            w = D_800FF668_PTR[0x100 + p[0x87] * 8 + p[0x88]];
            p[0x86] = 0;
            p[5] = w;
            return;
        }
        tbl = (s32)(D_800FF668_PTR + 0x100);
        i = p[0x87];
        if (*(u8*)(p[0x88] + (i << 3) + tbl) == 0xFF) {
            p[0x87] = func_8002D2D4() & 0xF;
            p[0x88] = 0;
            p[5] = *(u8*)(p[0x87] * 8 + p[0x88] + tbl);
        } else {
            p[5] = *(u8*)(p[0x88] + (i << 3) + tbl);
        }
        p[0x88]++;
    }
}
#undef D_800FF668_PTR
