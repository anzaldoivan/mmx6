#include "common.h"
#include "mmx6/x4.h"
#define M2C_UNK s32

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

M2C_UNK func_800179A4(void*, M2C_UNK); /* extern */
void func_80029F38();                  /* extern */
#define SET_ANIM(o, n) ((void (*)(void*, s32))func_800179A4)((o), (n))
extern M2C_UNK D_8007451C;
extern u8 D_800970B4;
extern M2C_UNK D_800FB964;
extern M2C_UNK D_800FB968[];
extern M2C_UNK D_800FB9A8;
extern M2C_UNK D_800FB9AC;
extern M2C_UNK D_800FBA58;
extern u8 D_800FBAE0[][8];
extern u8 D_800FBB60[][8][4];
extern s16 D_800FBEF8[][4];
extern u16 D_800FCFEC;

void func_800EA13C(void* arg0) {
    struct X4_MainObj* self = arg0;
    s32 kind;
    s32 idx;
    u16 cnt;

    self->unk7C = 0;
    self->unk7E = 2;
    self->contact_damage = 1;
    self->hp = 0x7F;
    self->invincibility_timer = 0;
    self->bg_offset = D_800970B4;
    self->unk15 = 0;
    self->animation_table = (const u8* const*)&D_800FBA58;
    self->unk16 = 7;
    M2C_FIELD(arg0, u8*, 0x86) = 0x40;
    self->air_state = 1;
    M2C_FIELD(arg0, u8*, 0x8A) = 0;
    M2C_FIELD(arg0, u8*, 0x89) = 0;
    M2C_FIELD(arg0, u8*, 0x8C) = 0;
    M2C_FIELD(arg0, u8*, 0x8B) = 0;
    self->terrain_box = 0;
    self->hurt_box = 0;
    self->attack_box = 0;
    self->collision_data = &D_8007451C;
    self->x_speed = 0;
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
    cnt = D_800FCFEC;
    M2C_FIELD(arg0, u16*, 0x84) = cnt;
    D_800FCFEC = cnt + 1;
    kind = self->unk2 & 0xF0;
    if (kind == 0x00) {
        M2C_FIELD(arg0, u8*, 0x88) = (u8)self->unk2 & 0xF;
        func_800179A4(arg0, M2C_FIELD(arg0, u8*, 0x88) + 8);
        self->state = 1;
        self->action = 3;
    } else if (kind == 0x10) {
        M2C_FIELD(arg0, u8*, 0x88) = (u8)self->unk2 & 0xF;
        func_800179A4(arg0, M2C_FIELD(arg0, u8*, 0x88) + 8);
        self->state = 1;
        self->action = 4;
    } else if (kind == 0x20) {
        M2C_FIELD(arg0, u8*, 0x88) = (u8)self->unk2 & 0xF;
        self->hurt_box = &D_800FB964;
        func_800179A4(arg0, M2C_FIELD(arg0, u8*, 0x88));
        self->state = 1;
        self->action = 2;
    } else if (kind == 0x30) {
        M2C_FIELD(arg0, u8*, 0x88) = (u8)self->unk2 & 0xF;
        self->hurt_box = &D_800FB968[M2C_FIELD(arg0, u8*, 0x88)];
        func_800179A4(arg0, M2C_FIELD(arg0, u8*, 0x88) + 0x10);
        self->state = 2;
        self->action = 2;
    } else if (kind == 0x40) {
        M2C_FIELD(arg0, u8*, 0x87) = D_800FBAE0[(u8)self->unk2 & 0xF][4];
        self->unk2 = D_800FBAE0[(u8)self->unk2 & 0xF][0] + 0x40;
        M2C_FIELD(arg0, u8*, 0x88) =
            D_800FBB60[self->unk2 & 0xF][M2C_FIELD(arg0, u8*, 0x87)][0];
        self->hurt_box = &D_800FB968[M2C_FIELD(arg0, u8*, 0x88)];
        func_800179A4(arg0, M2C_FIELD(arg0, u8*, 0x88) + 0x10);
        self->state = 2;
        self->action = 2;
    } else if (kind == 0x50) {
        if ((u32)(((u8)self->unk2 & 0xF) - 4) < 2) {
            SET_ANIM(arg0, 0x20);
            self->hurt_box = &D_800FB9AC;
        } else {
            SET_ANIM(arg0, 0x21);
            self->hurt_box = &D_800FB9A8;
        }
        switch ((u8)self->unk2 & 0xF) {
        case 0:
            func_80029F38(D_800FBEF8[0][0], D_800FBEF8[0][2], D_800FBEF8[0][1],
                          D_800FBEF8[0][3], 0);
            break;
        case 1:
            func_80029F38(D_800FBEF8[1][0], D_800FBEF8[1][2], D_800FBEF8[1][1],
                          D_800FBEF8[1][3], 0);
            break;
        case 2:
            func_80029F38(D_800FBEF8[2][0], D_800FBEF8[2][2], D_800FBEF8[2][1],
                          D_800FBEF8[2][3], 0);
            break;
        case 3:
            break;
        case 4:
            func_80029F38(D_800FBEF8[3][0], D_800FBEF8[3][2], D_800FBEF8[3][1],
                          D_800FBEF8[3][3], 0);
            break;
        case 5:
            func_80029F38(D_800FBEF8[4][0], D_800FBEF8[4][2], D_800FBEF8[4][1],
                          D_800FBEF8[4][3], 0);
            break;
        }
        self->state = 3;
        self->action = 2;
    }
    self->action_phase = 0;
}
