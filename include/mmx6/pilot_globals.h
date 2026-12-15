// prog main | system pilot | range -
/* mmx6/pilot_globals.h -- the declarations the pilot systems player/weapon still repeated per file, all in unit
 * 32208 (hand-edited; Phase 2.5 T10.c5). Not included by x4.h, player.h or object.h (C0331): g_playthrough_state
 * carries other types in non-pilot files (g_Player did until 3.3 T5.c1). The functions stay unprototyped so every caller's
 * argument list fits; ZeroObjectState is `s32` as unit 32208 declares it (unit 120A0 has it `void`).
 * Phase 3.3 T5.c1: these are the one declaration spelling every src/ file uses for g_Player, func_8002F288
 * (+func_8002CB50), move_object and func_80030ECC. A return type steers the caller's register allocation
 * (void frees v0 after the call), so a caller whose bytes need the other type casts at its call. */
#ifndef MMX6_PILOT_GLOBALS_H
#define MMX6_PILOT_GLOBALS_H

#include "common.h"
#include "mmx6/x4.h"
#include "mmx6/engine_state.h"

extern struct X4_PlayerObj
    g_Player; // 0x800970A0, the struct at include/mmx6/player.h:15
// defined void at src/shared/main/animate_object.c:4; s32 casts at main/80037130.c:40, rock_02/800E9B90.c:1786,
// rock_07/800EB87C.c:1940, :1974, rock_10/800E9E4C.c:1182, rock_15/800E9860.c:1065, :1242, rock_16/800E9898.c:2342,
// rock_22/800E9BD8.c:6640, :6647, rock_31/800E9C34.c:735, rock_40/800FA15C.c:150, shared/main/func_80048628.c:45,
// :55, :61, :96, :107, shared/rock_04/func_800F31A4.c:20, func_800F5888.c:17, shared/rock_10/func_800F5990.c:40,
// func_800FA710.c:16, shared/rock_11/func_800F8064.c:22, func_800F8390.c:36, shared/rock_15/func_800EC974.c:20
void animate_object();
// defined void at src/shared/rock_02/func_800F82C0.c:11; relocdef alias of animate_object (rock_05)
void func_800F82C0();
// defined void at src/rock_23/800F3ED4.c:658; relocdef alias of func_800F82C0 (config/us/dedup_registry.txt)
void func_800F6FC8();
// no C definition (rock_44); relocdef alias of func_800F82C0 (config/us/dedup_registry.txt)
void func_80100BE8();
// 0x8002D2B0 is move_object; relocdef alias of animate_object in rock_09 and rock_30 (config/us/dedup_registry.txt)
void func_8002D2B0();
// relocdef names of void bodies: src/shared/rock_08/func_800F32A8.c:6 (rock_15), src/shared/rock_11/func_800EA650.c:15 (rock_32)
void func_800EA334();
// defined void at src/rock_30/800E98AC.c:720; s32 cast at shared/rock_28/func_800EFC54.c:109
void func_800EC5B8();
// defined void at src/rock_09/800E992C.c:1148 and src/rock_32/800E9860.c:426
void func_800ECA70();
// defined void at src/rock_15/800EDE88.c:719, src/rock_16/800E9898.c:2591, src/rock_30/800EE214.c:245
void func_800EEF78();
// ZeroObjectState, despawn_object, func_8002CA54, func_8002C9D4, func_8002C9B0 are one name family (relocdef aliases of
// despawn_object, config/us/dedup_registry.txt); none returns a value. s32: void changes the bytes of main/51158.c
// func_800524B8, rock_00/1EA000.c func_801F2E0C, rock_06/E9860.c func_800F1EC4, rock_28/E9860.c func_800EFC54.
// end_dash and memcard_write_save_file are relocdef names of the same callee but keep their own declarations: an s32
// definition changes end_dash's bytes (main/3AAD0.c), a void one memcard_write_save_file's (rock_20/save_file.c returns 0/1/2).
// defined s32 at src/main/object/object_slot.c:7
s32 ZeroObjectState();
// defined s32 at src/shared/main/despawn_object.c:9
s32 despawn_object();
// defined s32 at src/main/8002C9D4.c:14
s32 func_8002CA54();
// defined s32 at src/shared/main/func_8002C9D4.c:9
s32 func_8002C9D4();
// no C definition; relocdef alias of despawn_object (rock_19)
s32 func_8002C9B0();
// defined void at src/main/8002E47C.c:175; s32 casts at rock_00/801EE05C.c:1148, rock_06/800E9860.c:1316,
// shared/rock_10/func_800F990C.c:21, shared/rock_15/func_800EC974.c:30, shared/rock_28/func_800EFC54.c:121
void func_8002F288();
// defined void at src/main/8002C9D4.c:68; relocdef alias of func_8002F288 and animate_object (config/us/dedup_registry.txt);
// s32 casts at main/8004755C.c:786, shared/main/func_80048628.c:97, :121
void func_8002CB50();
// no C definition (rock_14); relocdef alias of func_8002CB50 (config/us/dedup_registry.txt)
void func_80031DA8();
// defined void at src/main/object/object_8002D2B0.c:8 (one caller casts to s32: rock_06/800E9860.c:619)
void move_object();
// defined s32 at src/shared/main/func_80030ECC.c:21
s32 func_80030ECC();

#endif /* MMX6_PILOT_GLOBALS_H */
