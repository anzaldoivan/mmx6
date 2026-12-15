#include "common.h"
#define M2C_UNK s32

M2C_UNK func_80016C48(M2C_UNK, M2C_UNK, void*);
M2C_UNK func_80017A04();
void* func_8002C458();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK func_8002D230(void*);
s32 func_8002D2D4();
s32 func_80031474(void*);
M2C_UNK func_80049E50(void*);
void func_800FB110(void*, s32);

extern u8 D_800CCF38;
extern u8 D_800CCF5F;
extern s32 D_800FEEC4;
extern s32 D_800FEEC8;
extern s16 D_800FEED0;
extern void* D_800FEED4;

void func_800FB53C(u8* arg0) {
    u8 rate[4] = {60, 50, 40, 30};
    u8* p;
    u8* d;
    s32 ok;
    u8 t;

    arg0[0x15] = ((u8*)D_800FEED4)[0x15];
    d = ((u8*)D_800FEED4);
    *(u16*)(arg0 + 0xA) = *(u16*)(d + 0xA);
    *(u16*)(arg0 + 0xE) = *(u16*)(d + 0xE);
    if (D_800FEEC4 != 0) {
        arg0[4] = 2;
        return;
    }
    if (D_800FEEC8 != 0 && *(s8*)(arg0 + 5) != 4) {
        arg0[5] = 4;
    }
    switch (*(s8*)(arg0 + 5)) {
    case 0:
        t = ((u8*)D_800FEED4)[0x17];
        if (t == 0x1F) {
            if (*(s8*)(arg0 + 2) == 0) {
                func_800FB110(arg0, 0);
            } else {
                func_800FB110(arg0, 1);
            }
            arg0[5] = 1;
            arg0[6] = 0;
        } else if (t == 0x13) {
            if (*(s8*)(arg0 + 2) == 0) {
                func_800FB110(arg0, 0x14);
            } else {
                func_800FB110(arg0, 0x15);
            }
            arg0[5] = 2;
            arg0[6] = 0;
        } else if (t == 0xD) {
            if (*(s8*)(arg0 + 2) == 0) {
                func_800FB110(arg0, 0xE);
            } else {
                func_800FB110(arg0, 0xF);
            }
            arg0[5] = 3;
            arg0[6] = 0;
        }
        break;
    case 1:
        switch (*(s8*)(arg0 + 6)) {
        case 0:
            if (((u8*)D_800FEED4)[0x17] == 4) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 5);
                } else {
                    func_800FB110(arg0, 6);
                }
                arg0[6]++;
            }
            break;
        case 1:
            if (((u8*)D_800FEED4)[0x17] == 7) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 8);
                } else {
                    func_800FB110(arg0, 9);
                }
                arg0[6]++;
            }
            break;
        case 2:
            if (((u8*)D_800FEED4)[0x17] == 0xA) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 0xB);
                } else {
                    func_800FB110(arg0, 0xC);
                }
                arg0[5] = 0;
                arg0[6] = 0;
            }
            break;
        }
        break;
    case 2:
        if (((u8*)D_800FEED4)[0x17] == 0xA) {
            if (*(s8*)(arg0 + 2) == 0) {
                func_800FB110(arg0, 0xB);
            } else {
                func_800FB110(arg0, 0xC);
            }
            arg0[5] = 0;
            arg0[6] = 0;
            break;
        }
        ok = 0;
        if (*(s16*)(((u8*)D_800FEED4) + 0x7C) == 0) {
            arg0[0x45] = 0;
            ok = *(s8*)(((u8*)D_800FEED4) + 7) == *(s8*)(arg0 + 2);
        }
        if (ok) {
            p = func_8002C458();
            if (p != 0) {
                p[0] = arg0[0];
                p[1] = arg0[1];
                p[2] = arg0[2] + 2;
                *(s32*)(p + 0x7C) = *(s32*)(arg0 + 0x7C);
            }
        }
        break;
    case 3:
        switch (*(s8*)(arg0 + 6)) {
        case 0:
            if ((u8)(((u8*)D_800FEED4)[0x17] - 0x1C) < 2) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 2);
                } else {
                    func_800FB110(arg0, 3);
                }
                arg0[6]++;
            }
            break;
        case 1:
            if (((u8*)D_800FEED4)[0x17] == 0x1E) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 0);
                } else {
                    func_800FB110(arg0, 1);
                }
                arg0[6]++;
            }
            break;
        case 2:
            if ((u8)(((u8*)D_800FEED4)[0x17] - 0x1C) < 2) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 2);
                } else {
                    func_800FB110(arg0, 3);
                }
                arg0[6]++;
            } else if (*(s8*)(((u8*)D_800FEED4) + 5) == 7) {
                ok = 0;
                if (*(s32*)(((u8*)D_800FEED4) + 0x20) != 0) {
                    if (*(u32*)(arg0 + 0x90) % 14 == 0) {
                        if (*(s8*)(arg0 + 2) == 0) {
                            ((u8*)D_800FEED4)[7] = func_8002D2D4() & 1;
                        }
                        if (*(s8*)(((u8*)D_800FEED4) + 7) == *(s8*)(arg0 + 2)) {
                            ok = 1;
                        }
                    }
                }
                if (ok) {
                    func_80016C48(2, 0x3A, arg0);
                    p = func_8002C458();
                    if (p != 0) {
                        p[0] = arg0[0];
                        p[1] = arg0[1];
                        p[2] = arg0[2] + 4;
                        *(s32*)(p + 0x7C) = *(s32*)(arg0 + 0x7C);
                    }
                    p = func_8002C458();
                    if (p != 0) {
                        p[0] = arg0[0];
                        p[1] = arg0[1];
                        p[2] = arg0[2] + 6;
                        *(s32*)(p + 0x7C) = *(s32*)(arg0 + 0x7C);
                    }
                }
            } else if (*(s8*)(((u8*)D_800FEED4) + 5) == 8) {
                ok = 0;
                if (*(s32*)(((u8*)D_800FEED4) + 0x20) != 0) {
                    if (*(u32*)(arg0 + 0x90) % rate[D_800CCF5F] == 0) {
                        if (*(s8*)(arg0 + 2) == 0) {
                            ((u8*)D_800FEED4)[7] = func_8002D2D4() & 1;
                        }
                        if (*(s8*)(((u8*)D_800FEED4) + 7) == *(s8*)(arg0 + 2)) {
                            ok = 1;
                        }
                    }
                }
                if (ok) {
                    func_80016C48(2, 0x3A, arg0);
                    p = func_8002C458();
                    if (p != 0) {
                        p[0] = arg0[0];
                        p[1] = arg0[1];
                        p[2] = arg0[2] + 8;
                        *(s32*)(p + 0x7C) = *(s32*)(arg0 + 0x7C);
                    }
                    p = func_8002C458();
                    if (p != 0) {
                        p[0] = arg0[0];
                        p[1] = arg0[1];
                        p[2] = arg0[2] + 0xA;
                        *(s32*)(p + 0x7C) = *(s32*)(arg0 + 0x7C);
                    }
                }
            }
            break;
        case 3:
            if (((u8*)D_800FEED4)[0x17] == 0x10) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 0x11);
                } else {
                    func_800FB110(arg0, 0x12);
                }
                arg0[6]++;
            }
            break;
        case 4:
            if (((u8*)D_800FEED4)[0x17] == 0xA) {
                if (*(s8*)(arg0 + 2) == 0) {
                    func_800FB110(arg0, 0xB);
                } else {
                    func_800FB110(arg0, 0xC);
                }
                arg0[5] = 0;
                arg0[6] = 0;
            }
            break;
        }
        break;
    case 4:
        if (((u8*)D_800FEED4)[0x17] != 0xA) {
            return;
        }
        if (*(s8*)(arg0 + 2) == 0) {
            func_800FB110(arg0, 0xB);
        } else {
            func_800FB110(arg0, 0xC);
        }
        arg0[5] = 0;
        arg0[6] = 0;
        break;
    }
    if (*(s8*)(arg0 + 0x5C) != 0) {
        if ((*(s8*)(arg0 + 5) == 0 || *(s8*)(arg0 + 5) == 2) &&
            func_80031474(arg0) < 0) {
            func_80049E50(arg0);
            arg0[0x5C] = 0;
            if (*(s8*)(arg0 + 2) == 0) {
                D_800FEED0 |= 1;
            } else {
                D_800FEED0 |= 2;
            }
            *(u16*)(arg0 + 0x42) &= 0x7FFF;
        }
    } else if (*(s32*)(arg0 + 0x8C) == 0) {
        if (D_800FEED0 == 3 || D_800CCF38 == 2) {
            *(s32*)(arg0 + 0x8C) = 0x294;
        }
    } else if (--*(s32*)(arg0 + 0x8C) == 0) {
        if (*(s8*)(arg0 + 2) == 0) {
            D_800FEED0 &= ~1;
        } else {
            D_800FEED0 &= ~2;
        }
        func_80016C48(2, 0x41, arg0);
        arg0[0x5C] = 0x10;
    }
    if (*(s8*)(arg0 + 0x5C) != 0 ||
        ((u32) * (s32*)(arg0 + 0x8C) < 0x3C && (*(s32*)(arg0 + 0x8C) & 1))) {
        func_8002CCB0(arg0, 0x80, 0x80);
    }
    func_80017A04(arg0);
    ((void (*)(void*))func_8002D230)(arg0);
    *(s32*)(arg0 + 0x90) = (*(s32*)(arg0 + 0x90) + 1) & 0x7FFF;
}
