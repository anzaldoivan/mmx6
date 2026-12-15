#include "common.h"
#include "mmx6/version_values.h"
#include "mmx6/x4.h"

void build_mission_report_list(u8* arg0);
void func_8001BD40();
void func_800F02A0(s32, s32, s32, s32);
void func_800F0784(s32);
#include "mmx6/state.h"

// 0x800EAC28 init_mission_report: clamps two counters at 9999, builds the mission report list and places the report text items.
// basis: xref build_mission_report_list (docs/leads/derived.tsv:34)
// callers: none known (no jal caller)
void init_mission_report(u8* arg0) {
    extern u8 g_playthrough_state[];
    u8* e;

    if ((s8)g_playthrough_state[0x27] == 1) {
        s32 v = *(u16*)(g_playthrough_state + 0x6A) & 0x8000;
        if (v != 0) {
            v = 4;
        } else {
            v = 2;
        }
        arg0[0x39] = v;
    }
    e = g_playthrough_state;
    if (*(s16*)(e + 0xD2) >= 0x270F) {
        *(s16*)(e + 0xD2) = 0x270F;
    }
    if (*(s16*)(e + 0xD4) >= 0x270F) {
        *(s16*)(e + 0xD4) = 0x270F;
    }
    build_mission_report_list(arg0);
    func_8001BD40();
    e[0x28] = 1;
    arg0[3] = 4;
    func_800F0784(4);
    func_800F02A0((u8)(0x8C), (s8)(1), (s32)(0x108), (s16)(0x9E));
    func_800F02A0((u8)(0x8D), (s8)(1), (s32)(0x108), (s16)(0xB0));
#if !(VERSION < VER_US)
    func_800F02A0((u8)(0xDB), (s8)(1), (s32)(0x1F2), (s16)(0xB0));
#endif
    func_800F02A0((u8)(0x8E), (s8)(1), (s32)(0x108), (s16)(0xBE));
    func_800F02A0((u8)(0x8F), (s8)(1), (s32)(0x108), (s16)(0xCC));
    func_800F02A0((u8)(0x90), (s8)(1), (s32)(0), (s16)(0));
    D_80097420.transition.selection = 0;
    arg0[2]++;
}
