#include "common.h"
#include "mmx6/object.h"

#define M2C_UNK s32
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 despawn_object(); /* extern */
s32 func_8002CA54();  /* extern */

void func_800F23E4(struct ObjectHeader* arg0) {
    if (arg0->state == 4) {
        func_8002CA54();
        return;
    }
    despawn_object();
}
