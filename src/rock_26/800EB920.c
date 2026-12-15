#include "common.h"
#define M2C_UNK s32
#include "mmx6/x4.h"
#include "mmx6/globals.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern struct X4_PlayerObj g_Player;
extern s32 D_800EF6F0;
extern s32 D_800EF6F4;
extern s32 D_800EF6F8;
extern s32 D_800EF9D0;

// clang-format off
#include "../shared/rock_26/func_800EB920.c"

#include "../shared/rock_26/func_800EBD84.c"
// clang-format on

#define func_800F0CF4 func_800EC0E4
#define g_Player g_Player
#include "../shared/rock_07/func_800F0CF4.c"
#undef func_800F0CF4
#undef g_Player

#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void func_800EC498(void* arg0) {
    M2C_FIELD(arg0, s8*, 0x1C) = 0;
    M2C_FIELD(arg0, s8*, 0x1E) = 0;
    M2C_FIELD(arg0, s32*, 0x14) = 0;
    M2C_FIELD(arg0, s32*, 0x18) = 0;
    M2C_FIELD(arg0, u8*, 4) = (u8)(M2C_FIELD(arg0, u8*, 4) + 1);
}

// clang-format off
#define func_800EDF3C func_800EC4B8
#define D_800F6C40 D_800EFAD8
#include "../shared/rock_04/func_800EDF3C.c"
#undef func_800EDF3C
#undef D_800F6C40
// clang-format on

#define func_800EE038 func_800EC5B4
#define g_Player g_Player
#include "../shared/rock_04/func_800EE038.c"
#undef func_800EE038
#undef g_Player

#define D_800F6C34 D_800EFACC
#define func_800EE208 func_800EC784
#include "../shared/rock_04/func_800EE208.c"
#undef func_800EE208
#undef D_800F6C34

#define func_800EE258 func_800EC7D4
#include "../shared/rock_04/func_800EE258.c"
#undef func_800EE258
