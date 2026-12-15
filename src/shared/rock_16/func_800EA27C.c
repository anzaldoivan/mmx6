#include "common.h"
#include "mmx6/x4.h"

struct X4_VisualObj* func_8002C398(void);

void func_800EA27C(void) {
    struct X4_VisualObj* v;
    s32 i;

    for (i = 0; i < 2; i++) {
        v = func_8002C398();
        if (v != NULL) {
            v->active = 1;
            v->id = 0x13;
            v->unk2 = i;
        }
    }
    for (i = 0; i < 0x30; i++) {
        v = func_8002C398();
        if (v != NULL) {
            v->active = 1;
            v->id = 0x13;
            v->unk2 = i + 2;
        }
    }
    for (i = 0; i < 2; i++) {
        v = func_8002C398();
        if (v != NULL) {
            v->active = 1;
            v->id = 0x13;
            v->unk2 = i + 0x32;
        }
    }
    for (i = 0; i < 2; i++) {
        v = func_8002C398();
        if (v != NULL) {
            v->active = 1;
            v->id = 0x13;
            v->unk2 = i + 0x34;
        }
    }
    for (i = 0; i < 9; i++) {
        v = func_8002C398();
        if (v != NULL) {
            v->active = 1;
            v->id = 0x13;
            v->unk2 = i + 0x36;
        }
    }
    v = func_8002C398();
    if (v != NULL) {
        v->active = 1;
        v->id = 0x13;
        v->unk2 = 0x3F;
    }
}
