#include "common.h"
#include "mmx6/x4.h"
#define SPAD4C (*(u8**)0x1F80004C)

void func_800EC9C8(struct X4_MainObj* arg0) {
    switch ((s8)SPAD4C[0x82]) {
    case 1:
    case 5:
        SPAD4C[0x85] = SPAD4C[0x86];
        return;
    case 3:
    case 7:
        SPAD4C[0x85] = SPAD4C[0x87];
        return;
    case 2:
    case 4:
    case 6:
    case 8:
        SPAD4C[0x85] = SPAD4C[0x88];
        return;
    }
}
