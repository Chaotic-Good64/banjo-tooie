#include "ch/minegrilldoor.h"

extern ActorData D_80800190_chminegrilldoor;

s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setPreset(Actor*, u32);

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[0x32];
    u16 unk6E;
} Struct_mine_grilldoor_arg0;

void chminegrilldoor_init(Struct_mine_grilldoor_arg0 *arg0) {
    arg0->unk6E = (u16) (arg0->unk6E & 0xFE00);
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, arg0->unk38 * 220.0f, 4, 0x43B) != 0) {
        _chdoormake_setPreset(arg0, 2);
    }
}

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chminegrilldoor_eh;

s32 _chdoor_eventHandler(Actor *, s32, s32);

s32 chminegrilldoor_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Struct_chminegrilldoor_eh *s = (Struct_chminegrilldoor_eh *)this;
    s32 v;
    s32 m;

    if (!flag_getValue(0x43B) && (arg1 >= 0x79) && (arg1 < 0x7D)) {
        v = arg1 - 0x79;
        m = (v & 2) ? 2 : 1;
        s->unk6C_0 = (s->unk6C_0 & (3 - m)) + (v & 1) * m;
        if (s->unk6C_0 == 3) {
            flag_setValueTrue(0x43B);
            _capod_entrypoint_13(this->marker, NULL, 8, 0x10);
        }
        return 1;
    }
    return _chdoor_eventHandler(this, arg1, arg2);
}

void chminegrilldoor_update(Actor *arg0) {
    if ((*(s32 *)((u8 *)arg0 + 0x6C) & 0x1FF) == 3) {
        _chdoor_update();
    }
}

ActorData* chminegrilldoor_getActorData(void) {
    return &D_80800190_chminegrilldoor;
}

