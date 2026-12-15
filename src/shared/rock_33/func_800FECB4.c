#include "common.h"
#include "mmx6/x4.h"

void animate_object();
s32 open_text_box(s32, s32, s32);
s32 func_8002CCB0(void*, s32, s32);
s32 apply_object_motion();
extern struct X4_EngineObj g_playthrough_state;
extern u16* D_80100C24;
extern s16 D_80100C40;
extern s16 D_80100C42;

void func_800FECB4(struct X4_MainObj* self) {
    if (D_80100C40 == *(s16*)D_80100C24 * 2) {
        struct X4_EngineObj* e = &g_playthrough_state;
        if (e->stage != 0xC) {
            open_text_box(0, 0xFF, e->character_state.bytes[8]);
            e->character_state.bytes[8] = 1;
        }
        D_80100C42 = 2;
        self->unk7C = 0;
        self->action_phase++;
    }
    animate_object(self);
    apply_object_motion(self);
    func_8002CCB0(self, 0x40, 0x40);
}
