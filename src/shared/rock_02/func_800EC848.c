#include "common.h"
#define SPAD4C (*(u8**)0x1F80004C)

void func_800EC848(void* arg0) {
    SPAD4C[0x88] = SPAD4C[0x85] & 0xFE;
    switch (((s8*)SPAD4C)[0x85] & 0xFE) {
    case 0:
        SPAD4C[0x86] = 0x1E;
        SPAD4C[0x87] = 2;
        return;
    case 2:
    case 4:
    case 6:
        SPAD4C[0x86] = 0;
        SPAD4C[0x87] = 8;
        return;
    case 8:
        SPAD4C[0x86] = 6;
        SPAD4C[0x87] = 0xA;
        return;
    case 10:
    case 12:
    case 14:
        SPAD4C[0x86] = 8;
        SPAD4C[0x87] = 0x10;
        return;
    case 16:
        SPAD4C[0x86] = 0xE;
        SPAD4C[0x87] = 0x12;
        return;
    case 18:
    case 20:
    case 22:
        SPAD4C[0x86] = 0x10;
        SPAD4C[0x87] = 0x18;
        return;
    case 24:
        SPAD4C[0x86] = 0x16;
        SPAD4C[0x87] = 0x1A;
        return;
    case 26:
    case 28:
    case 30:
        SPAD4C[0x86] = 0x18;
        SPAD4C[0x87] = 0;
        return;
    }
}
