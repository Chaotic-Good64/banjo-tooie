#include "common.h"

typedef struct {
    u8 pad0[0x48];
    u8 *unk48; // small byte stack; [3] = count
    u8 *unk4C;
} Struct_1E6B700;
#define B700(self) ((Struct_1E6B700 *)(self))
void bs_setControlMode(Struct_1E6B700 *, s32);
void bs_pushControlFlags(Struct_1E6B700 *, s32);

s32 func_80091E10(void)
{
	return 0x4;
}

void func_80091E18(s32 arg0) 
{
}
void bs_resetControlFlags(Struct_1E6B700 *self) {
    B700(self)->unk48[3] = 0;
    bs_pushControlFlags(self, 0x7F);
}

void bs_pushControlFlags(Struct_1E6B700 *self, s32 value) {
    B700(self)->unk48[B700(self)->unk48[3]] = value;
    B700(self)->unk48[3]++;
}

void bs_popControlFlags(Struct_1E6B700 *self) {
    B700(self)->unk48[3]--;
}

s32 bs_hasControlFlags(Struct_1E6B700 *self, s32 mask) {
    return ((self->unk48 - (1 - self->unk48[3]))[0] & mask) == mask;
}

s32 func_80091EA0(void)
{
	return 0x1;
}

void player_setControlMode(s32 arg0)
{
    bs_setControlMode(arg0,0);
}

void bs_initControlMode(Struct_1E6B700 *self) {
    *B700(self)->unk4C = 0;
    bs_setControlMode(self, 1);
}


void player_updateControlMode(Struct_1E6B700 *arg0) {
    if (player_isStorageInactive() != 0) {
        bs_setControlMode(arg0, 3);
        return;
    }
    bs_setControlMode(arg0, 2);
}


void bs_updateControlMode(Struct_1E6B700 *arg0) {
    if ((*arg0->unk4C == 2) && (player_isStorageInactive() != 0)) {
        bs_setControlMode(arg0, 3);
    }
}


void bs_setControlMode(Struct_1E6B700 *arg0, s32 arg1) {
    if (arg1 == 3) {
        if (func_800F8B70() == 0) {
            func_800F9104(1);
            if (event_sendToAllActors(0x96, (*(s32 *)((s8 *)(arg0) + 0x184))) == 0) {
                player_restoreLastLocation(arg0);
            }
            goto block_4;
        }
    } else {
block_4:
        *arg0->unk4C = (u8) arg1;
    }
}

int player_isStorageInactive(void) {
    return func_800DB9B0() == 0;
}
