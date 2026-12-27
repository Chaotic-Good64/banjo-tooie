#include "common.h"

#include "ba/attach.h"

s32 baattach_getStructSize(void) {
    return sizeof(BaAttach);
}

s32 baattach_isActive(PlayerState *self) {
    if (self->attach->unk0) {
        return 1;
    } else {
        return 0;
    }
}

s32 baattach_setCallback(PlayerState *self, s32 arg1, void (*arg2)(s32, s32, s32, s32)) {
    self->attach->unk0 = arg1;
    self->attach->unk4 = arg2;
    return 1;
}

void baattach_free(PlayerState *self) {
    baattach_sendEvent(self, 3, 0, 0);
}

void baattach_reset(PlayerState *self) {
    self->attach->unk0 = 0;
}

void baattach_clearActive(PlayerState *self, s32 arg1) {
    if (self->attach->unk0) {
        self->attach->unk0  = 0;
    }
}

void baattach_sendEvent(PlayerState *self, s32 arg1, s32 arg2, s32 arg3) {
    s32 pad;
    s32 sp18 = self->attach->unk0;
    if (sp18) {
        self->attach->unk4(sp18, arg1, arg2, arg3);
    }
}
