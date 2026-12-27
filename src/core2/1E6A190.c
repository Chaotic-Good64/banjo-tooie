#include "common.h"

#include "core2/1E6A190.h"

extern f32 D_80117CC0;
extern f32 D_80117CFC;
extern f32 D_80117D80;

s32 func_800908A0(void) {
    return sizeof(BaUnknown20);
}

f32 *bablink_getSequence(s32 arg0) {
    switch (arg0) {
    case 0:
        return &D_80117D80;

    case 1:
        return &D_80117CFC;
    
    case 2:
        return &D_80117CC0;

    default:
        return NULL;
    }
}

void bablink_setMode(PlayerState *self, s32 arg1) {
    self->unk20->unk9 = arg1;
    if (arg1 == 1) {
        func_8009ADF0(self, 4, 0);
    } else {
        func_8009ADF0(self, 4, 1);
    }
}

void bablink_reset(PlayerState *self) {
    self->unk20->unk0 = 0;
    self->unk20->unk4 = 0.0f;
    self->unk20->unk8 = 0;
    self->unk20->unk9 = 0;
    bablink_setMode(self, 1);

}

void bablink_startSequence(PlayerState *self, s32 arg1) {
    self->unk20->unk0 = arg1;
    self->unk20->unk8 = 0;
    self->unk20->unk4 = bablink_getSequence(arg1)[0];
    bablink_setMode(self, 2);
}

void bablink_startDefaultSequence(PlayerState *self) {
    bablink_startSequence(self, 1);
}

void bablink_startIdleSequence(PlayerState *self) {
    bablink_startSequence(self, 0);
}

void bablink_startDeathSequence(PlayerState *self) {
    bablink_startSequence(self, 2);
}

void bablink_stop(PlayerState *self) {
    bablink_setMode(self, 1);
}

typedef struct {
    f32 unk0;
    u8 unk4;
    f32 unk8;
} Struct_1E6A190_entry;

void baeyes_setBlink(PlayerState *self, s32 i, f32 value);

void bablink_update(PlayerState *self) {
    Struct_1E6A190_entry *entry;
    f32 dt;

    dt = time_getDelta();
    while (dt > 0.0f) {
        self->unk20->unk4 -= dt;
        if (self->unk20->unk4 > 0.0f) {
            return;
        }
        dt = mlAbsF(self->unk20->unk4);
        entry = (Struct_1E6A190_entry *)bablink_getSequence(self->unk20->unk0) + self->unk20->unk8;
        baeyes_setBlink(self, entry->unk4, entry->unk8);
        entry++;
        if (entry->unk4 == 4) {
            if (entry->unk0 == 0.0f) {
                bablink_setMode(self, 1);
                return;
            }
            entry = (Struct_1E6A190_entry *)bablink_getSequence(self->unk20->unk0);
            self->unk20->unk8 = 0;
        } else {
            self->unk20->unk8++;
        }
        self->unk20->unk4 = entry->unk0;
    }
}
