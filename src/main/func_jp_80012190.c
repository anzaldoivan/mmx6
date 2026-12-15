/* JP only (config/jp/main.yaml c func_jp_80012190): head of JP main's JP-only unit 0x80012190..0x800134B0, the BIOS
   region check (X5 twin: mmx5 src/main/func_jp_80011EB8.c). func_jp_800121FC and func_jp_80012B34 follow as asm,
   then src/main/func_jp_80012190_tail.c (config/jp/main.manual.txt, C0637). Built under the per-unit triple
   gcc2.7.2-psx-aspsx2.86 plus tools/mmx6/aspsx_post.py (Makefile UNIT_TRIPLE_OBJS; docs/ops/compiler-pin.md
   ## Per-unit triple (3.5b T7)). US and EU never compile it. */
#include "common.h"

extern u8 D_jp_BFC7FF52; // BIOS ROM region byte ('A', 'E', 'J')
extern s32 D_jp_8006EC68;
extern s32 D_jp_8009016C;

void func_jp_80012190(void) {
    switch (D_jp_BFC7FF52) {
    case 'A':
        D_jp_8006EC68 = 1;
        D_jp_8009016C = 1;
        break;
    case 'E':
        D_jp_8006EC68 = 0;
        D_jp_8009016C = 2;
        break;
    case 'J':
    default:
        D_jp_8006EC68 = 1;
        D_jp_8009016C = 0;
        break;
    }
}
