/* JP only (config/jp/main.yaml c func_jp_80012190_tail): JP main's JP-only unit from func_jp_80012D08 to its end
   0x800134B0 (X5 twin: mmx5 src/main/func_jp_80011EB8.c, bodies ported with JP names). The unit's head is
   src/main/func_jp_80012190.c; func_jp_800121FC and func_jp_80012B34 sit between as asm (config/jp/main.manual.txt,
   C0637). Per-unit triple gcc2.7.2-psx-aspsx2.86 plus tools/mmx6/aspsx_post.py (Makefile UNIT_TRIPLE_OBJS;
   docs/ops/compiler-pin.md ## Per-unit triple (3.5b T7)). US and EU never compile it. */
#include "common.h"

extern s32 D_jp_8009016C;
extern u8 D_jp_8006EC10[];
extern u8 D_jp_8006EC11[];
extern u8* D_jp_8006EC48;
extern u8* D_jp_8006EC4C;
extern u8* D_jp_8006EC50;
extern u8* D_jp_8006EC54;
extern u8 D_jp_8006EC58[];
extern u8 D_jp_8006EC70[];
extern Sign8 D_jp_800100E0;
extern u8 D_jp_8006EC88[][2];
/* SPU register: the link PROVIDEs it at the address its name spells. */
extern s16 D_1F801DAA;

extern void ResetGraph(s32);
extern void StopCallback(void);
extern void SetDefDrawEnv(u8*, s32, s32, s32, s32);
extern void SetDefDispEnv(u8*, s32, s32, s32, s32);
extern void SetDrawEnv(u8*, u8*);
extern void DrawPrim(u8*);
extern void PutDispEnv(u8*);
extern void SetDispMask(s32);
extern void func_jp_8006B328(void);
extern s32 func_jp_8006B398(u8*);
extern s32 func_jp_8006B578(u32);
void func_jp_80012F64(u8* arg0, s16* arg1, u32 arg2);
void func_jp_800130D8(s16* arg0, u8* arg1, s32 arg2, u32 arg3);
s32 func_jp_8001328C(u8* arg0);
void func_jp_80013320(void);

void func_jp_80012D08(s32 arg0) {
    s32 i = 0;
    s32* p = 0;
    s32 k;

    *D_jp_8006EC48 = 1;
    *D_jp_8006EC54 = 7;
    do {
        *p = i;
        i++;
    } while (i < 4);
    *D_jp_8006EC48 = 1;
    *D_jp_8006EC50 = 0x18;
    *D_jp_8006EC48 = 0;
    // regalloc: keeps SYM(k) per use with k in a2
    k = arg0 * 4;
    i = 0;
    // a for loop adds an unused 8-byte frame under L4
    if (D_jp_8006EC11[k] != 0) {
        do {
            *D_jp_8006EC50 = D_jp_8006EC58[i];
            i++;
        } while (i < D_jp_8006EC11[k]);
    }
    *D_jp_8006EC48 = 0;
    *D_jp_8006EC4C = D_jp_8006EC10[arg0 * 4];
}
void func_jp_80012DF8(void) {
    // DRAWENV, DISPENV, DR_ENV, a 4-word prim, RECT {x, y, w, h}
    u8 draw[0x60];
    u8 disp[0x18];
    u32 pkt[16];
    u32 prim[4];
    s16 rect[4];
    s32 i;
    s32 t;
    s32 tx;
    s32 ty;
    u32 color;

    ResetGraph(1);
    StopCallback();
    ResetGraph(5);
    D_1F801DAA = 0;
    SetDefDrawEnv(draw, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(disp, 0, 0, 0x140, 0xF0);
    draw[0x18] = 1;
    SetDrawEnv((u8*)pkt, draw);
    DrawPrim((u8*)pkt);
    PutDispEnv(disp);
    prim[0] = 0x02000000;
    prim[1] = 0xE6000002;
    prim[2] = 0;
    DrawPrim((u8*)prim);
    color = 0xFFFF;
    i = 0;
    rect[2] = D_jp_8006EC70[D_jp_8009016C * 0xC + 2];
    rect[3] = 1;
    do {
        t = D_jp_8009016C * 0xC;
        tx = *(u16*)(D_jp_8006EC70 + t + 4);
        ty = *(u16*)(D_jp_8006EC70 + t + 6);
        rect[0] = tx + i;
        rect[1] = ty + i;
        func_jp_80012F64(*(u8**)(D_jp_8006EC70 + t + 8), rect, color);
        color = 0x8000;
        i++;
    } while (i < 2);
    func_jp_80013320();
    SetDispMask(1);
    func_jp_8006B328();
}
void func_jp_80012F64(u8* arg0, s16* arg1, u32 arg2) {
    u8* start = arg0;
    s32 n;
    s32 head;
    u32 r;
    u8 c;
    u8* cp;

    n = func_jp_8006B398(arg0);
    head = arg1[0];
    if (arg0 < start + n) {
        do {
            c = *arg0;
            if (c == 0xA) {
                arg1[0] = head;
                arg1[1] = (u16)arg1[1] + 0x12;
            } else if (D_jp_8009016C == 0) {
                u32 c2 = *(volatile u8*)arg0;

                arg0++;
                cp = (u8*)func_jp_8006B578(*(volatile u8*)arg0 | (c2 << 8));
                func_jp_800130D8(arg1, cp, arg2, 7);
                arg1[0] = (u16)arg1[0] + 1 + (u16)arg1[2];
            } else if (c == 0x20) {
                arg1[0] = (u16)arg1[0] + 8;
            } else {
                cp = (u8*)((*(volatile u8*)arg0 - 0x21) * 0xF + 0xBFC7F8DE);
                r = func_jp_8001328C(cp);
                arg1[2] = (u16)(r - (r >> 16) + 1);
                func_jp_800130D8(arg1, cp, arg2, r);
                arg1[0] = (u16)arg1[0] + 2 + (u16)arg1[2];
            }
            arg0++;
        } while (arg0 < start + n);
    }
}
void func_jp_800130D8(s16* arg0, u8* arg1, s32 arg2, u32 arg3) {
    u32 pkt[4];
    s16 row[16];
    s32 y0;
    s16* p;
    s16 v;
    s32 x0;
    s32 i;
    s32 j;
    s32 k;
    s32 span;
    u16 start;
    s32 bit;
    s32 t;
    s32 end;

    start = arg3;
    span = arg3 >> 16;
    do {
    } while (0); // !FAKE: loop note keeps sched1 from sinking the srl
    x0 = arg0[0];
    y0 = arg0[1];
    i = 0;
    pkt[0] = (((arg0[2] + 1) >> 1) + 3) << 24;
    pkt[1] = 0xA0000000;
    pkt[3] = *(u32*)(arg0 + 2);
    do {
        p = row;
        j = 0;
        t = D_jp_8009016C * 0xC;
        if (D_jp_8006EC70[t] != 0) {
            do {
                k = start;
                if (k >= (span & 0xFFFF)) {
                    end = (u16)span;
                    do {
                        bit = (*arg1 >> k) & 1;
                        v = bit >>
                            1; // !FAKE: non-constant zero keeps the select a branch
                        *p++ = bit ? arg2 : v;
                        k--;
                    } while (k >= end);
                }
                j++;
                arg1++;
                t = D_jp_8009016C * 0xC;
            } while (j < D_jp_8006EC70[t]);
        }
        j = 0;
        do {
            pkt[2] = *(u32*)arg0;
            DrawPrim((u8*)pkt);
            arg0[0] = (u16)arg0[0] + 1;
            j++;
        } while (j < 2);
        arg0[0] = x0;
        arg0[1] = (u16)arg0[1] + 1;
        i++;
    } while (i < 0xF);
    arg0[1] = (u16)y0;
}
s32 func_jp_8001328C(u8* arg0) {
    s32 hi = 0;
    s32 lo = 7;
    s32 i;
    s32 j;

    for (i = 14; i >= 0; i--) {
        s32 first = 1;

        for (j = 7; j >= 0; j--) {
            if ((*arg0 >> j) & 1) {
                if (first) {
                    if ((u16)hi < j) {
                        hi = j;
                    }
                    if (j < (u16)lo) {
                        lo = j;
                    }
                    first = 0;
                } else if (j < (u16)lo) {
                    lo = j;
                }
            }
        }
        arg0++;
    }
    return (lo << 16) | (u16)hi;
}

void func_jp_80013320(void) {
    // POLY_F4 as words: tag, code and color, four xy
    u32 prim[6];
    s8 sign[4][2];
    s32 i;
    s32 j;
    s32 k;
    s32 h;
    s32 n;

    prim[0] = 0x05000000;
    prim[1] = 0x280000FF;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            // struct copy: the 8 bytes load as lwl/lwr pairs
            *(Sign8*)sign = D_jp_800100E0;
            for (k = 0; k < 4; k++) {
                h = (k + 2) >> 2;
                n = i + (k & 1);
                prim[k + 2] =
                    ((sign[j][1] * D_jp_8006EC88[16 - n][h] + 0x78) << 16) |
                    (sign[j][0] * D_jp_8006EC88[n][h] + 0xA0);
            }
            DrawPrim((u8*)prim);
        }
    }
    prim[2] = 0x500070;
    prim[3] = 0x480078;
    prim[4] = 0xA800C8;
    prim[5] = 0xA000D0;
    DrawPrim((u8*)prim);
}
