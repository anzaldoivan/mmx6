#include "common.h"
#include "mmx6/version_values.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_8002EE10(void*);
extern M2C_UNK D_800FE82C;
#define D_800FEECE (*(u16*)((u8*)&D_800FE82C + 0x6A2 - ROCK_38_800FE82C_CUT))
#define D_800FEE68                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x63C - ROCK_38_800FE82C_CUT))
#define D_800FEE74                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x648 - ROCK_38_800FE82C_CUT))
#define D_800FEE80                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x654 - ROCK_38_800FE82C_CUT))
#define D_800FEE8C                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x660 - ROCK_38_800FE82C_CUT))
#define D_800FEE98                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x66C - ROCK_38_800FE82C_CUT))
#define D_800FEEA4                                                             \
    ((void (**)(void*))((u8*)&D_800FE82C + 0x678 - ROCK_38_800FE82C_CUT))

void func_800FB3E8(void* arg0) {
    if (M2C_FIELD(arg0, s32*, 0x84) == 0 && M2C_FIELD(arg0, u8*, 0x70) == 0) {
        func_8002EE10(arg0);
    }
    M2C_FIELD(arg0, u8*, 3) = 0;
    D_800FEECE = M2C_FIELD(arg0, u16*, 0x42) & 0x8000;
    switch (M2C_FIELD(arg0, s8*, 2)) {
    case 0:
    case 1:
        D_800FEE68[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 2:
    case 3:
        D_800FEE74[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 4:
    case 5:
        D_800FEE80[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 6:
    case 7:
        D_800FEE8C[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 8:
    case 9:
        D_800FEE98[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    case 10:
    case 11:
        D_800FEEA4[M2C_FIELD(arg0, s8*, 4)](arg0);
        break;
    }
    if (D_800FEECE != 0) {
        M2C_FIELD(arg0, u16*, 0x42) |= D_800FEECE;
    } else {
        M2C_FIELD(arg0, u16*, 0x42) &= 0x7FFF;
    }
}
