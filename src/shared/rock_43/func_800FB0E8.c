#include "common.h"
#define M2C_UNK s32

M2C_UNK func_8002EE10(void*);
extern s32 D_800FDE30;

#define TBL(k) ((void (**)(s8*))((u8*)&D_800FDE30 + (k)))

void func_800FB0E8(s8* arg0) {
    func_8002EE10(arg0);
    arg0[3] = 0;
    switch (arg0[2]) {
    case 0:
        TBL(0x3E8)[arg0[4]](arg0);
        break;
    case 1:
    case 2:
        TBL(0x3F4)[arg0[4]](arg0);
        break;
    case 3:
        TBL(0x400)[arg0[4]](arg0);
        break;
    case 4:
    case 5:
        TBL(0x40C)[arg0[4]](arg0);
        break;
    case 6:
        TBL(0x418)[arg0[4]](arg0);
        break;
    case 7:
        TBL(0x424)[arg0[4]](arg0);
        break;
    case 8:
        TBL(0x430)[arg0[4]](arg0);
        break;
    case 9:
        TBL(0x43C)[arg0[4]](arg0);
        break;
    }
}
#undef TBL
