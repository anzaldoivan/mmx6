#include "../shared/commander_yammark/func_800F56B4.c"

#include "common.h"
#include "mmx6/rock_03.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();
s32 func_80030ECC();
s32 check_enemy_hits(void*);
M2C_UNK func_80049E50(void*);

#include "../shared/rock_03/func_800F56F8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F57BC(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "common.h"
#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 set_animation();
extern M2C_UNK D_800F7D6C;
void func_800F7D70(void);

#include "../shared/rock_03/func_800F57DC.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F58C8(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "../shared/commander_yammark/func_800F58E8.c"

#include "common.h"
#include "mmx6/rock_03.h"
#define M2C_UNK s32

M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
s32 func_80030ECC();
M2C_UNK func_80049E50(void*);

#include "../shared/rock_03/func_800F59A8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F5A98(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "../shared/commander_yammark/func_800F5AB8.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F5B70(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "../shared/commander_yammark/func_800F5B90.c"

#include "common.h"
#include "mmx6/rock_03.h"
#define M2C_UNK s32

s32 play_sound();
void animate_object();
M2C_UNK func_8002CCB0(void*, M2C_UNK, M2C_UNK);
M2C_UNK apply_object_motion();

#include "../shared/rock_03/func_800F5C78.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F5D38(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

#include "../shared/commander_yammark/func_800F5D58.c"

#include "../shared/commander_yammark/func_800F5E0C.c"

#include "common.h"

#define M2C_UNK s32

s32 ZeroObjectState(); /* extern */

void func_800F5EA4(void) {
    ((M2C_UNK(*)())ZeroObjectState)();
}

// clang-format off
INCLUDE_ASM("rock_03/nonmatchings/F3AD8", D_800F5EC4);
// clang-format on
