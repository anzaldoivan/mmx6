#include "common.h"
#include "mmx6/version_values.h"

void func_800F0218(u8* arg0) {
    u8* p = *(u8**)(arg0 + 0x50);

    arg0[3] = p[3];
    *(s16*)(arg0 + 0x42) = *(s16*)(p + 0x42);
    *(s16*)(arg0 + 0xA) = *(s16*)(p + 0xA) + ROCK_18_800F0218_X_OFFSET;
    *(s16*)(arg0 + 0xE) = *(s16*)(p + 0xE);
#if VERSION < VER_US
    switch (p[0x47]) {
    case 0:
    case 11:
    case 14:
        arg0[0x47] = 0x14;
        break;
    case 1:
        arg0[0x47] = 0x15;
        break;
    case 6:
        arg0[0x47] = 0x16;
        break;
    case 7:
        arg0[0x47] = 0x17;
        break;
    case 9:
        arg0[0x47] = 0x18;
        break;
    case 16:
        arg0[0x47] = 0x19;
        break;
    case 18:
        arg0[0x47] = 0x1A;
        break;
    default:
        arg0[3] = 0;
        break;
    }
#else
    switch (p[0x47]) {
    case 5:
        arg0[0x47] = 0x14;
        break;
    case 10:
        arg0[0x47] = 0x15;
        break;
    default:
        arg0[3] = 0;
        break;
    }
#endif
}
